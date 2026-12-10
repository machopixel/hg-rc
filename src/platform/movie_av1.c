/*
 * The movie player (movie.h): WebM files of AV1 video and Opus sound, in place of 1.2's DirectShow player
 * (hgshell.dll 0x10022be0 .. 0x10023063). The file is read packet by packet (nestegg); video packets wait in a
 * queue for dav1d, sound packets are decoded at once (libopus) into a ring that the mixer empties through a
 * stream voice. Each picture is shown when the movie's clock (milliseconds since the sound started) reaches its
 * time stamp.
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>
#include <dav1d/dav1d.h>
#include <nestegg/nestegg.h>
#include <opus.h>

#include "audio.h"
#include "movie.h"
#include "picture.h"
#include "../launcher/debug.h"

#define MOVIE_W 640
#define MOVIE_H 480
#define OPUS_RATE 48000u
#define OPUS_MAX_FRAMES 5760    /* 120 ms at 48 kHz, the longest Opus packet */
#define RING_SECONDS 4u
#define AHEAD_FRAMES (OPUS_RATE / 2u)   /* sound decoded ahead of the mixer: half a second */

typedef struct VideoPacket {
    uint8_t *data;
    size_t size;
    uint64_t time;      /* nanoseconds */
} VideoPacket;

struct Movie {
    FILE *file;
    nestegg *demux;
    int videoTrack;
    int audioTrack;     /* -1 for none */
    int demuxDone;

    Dav1dContext *dav1d;
    Dav1dData sending;  /* a packet dav1d has not taken yet */
    int picReady;
    Dav1dPicture pic;
    VideoPacket *queue;
    int queueCount, queueSize;

    OpusDecoder *opus;
    int channels;
    int skip;           /* frames still to drop at the start (Opus pre-skip) */
    int16_t *ring;      /* RING_SECONDS of interleaved samples */
    uint32_t ringFrames;
    uint64_t ringRead, ringWrite;   /* in frames, counting from the start */
    SDL_Mutex *lock;
    AudioVoice *voice;

    uint32_t *rgba;     /* the 640 x 480 picture */
};

/* ---- the file, for nestegg ---- */

/* the bytes read (fewer allowed), 0 at the end of the file, -1 on an error */
static int64_t FileRead(void *buffer, size_t length, void *user)
{
    FILE *f = (FILE *)user;
    size_t got = fread(buffer, 1, length, f);

    if (got > 0)
        return (int64_t)got;
    return ferror(f) ? -1 : 0;
}

static int FileSeek(int64_t offset, int whence, void *user)
{
    return fseek((FILE *)user, (long)offset, whence) == 0 ? 0 : -1;
}

static int64_t FileTell(void *user)
{
    return (int64_t)ftell((FILE *)user);
}

/* ---- sound ---- */

static uint64_t RingBuffered(Movie *m)
{
    uint64_t n;

    SDL_LockMutex(m->lock);
    n = m->ringWrite - m->ringRead;
    SDL_UnlockMutex(m->lock);
    return n;
}

/* the mixer's next block (audio thread): what the ring holds; silence while the file has more to give */
static uint32_t FillFromRing(void *user, int16_t *out, uint32_t frames)
{
    Movie *m = (Movie *)user;
    uint32_t n, i;
    uint64_t have;

    SDL_LockMutex(m->lock);
    have = m->ringWrite - m->ringRead;
    n = have < frames ? (uint32_t)have : frames;
    for (i = 0; i < n; i++) {
        uint32_t at = (uint32_t)((m->ringRead + i) % m->ringFrames);

        memcpy(out + (size_t)i * (size_t)m->channels, m->ring + (size_t)at * (size_t)m->channels,
               (size_t)m->channels * sizeof(int16_t));
    }
    m->ringRead += n;
    if (n < frames && !m->demuxDone) {
        memset(out + (size_t)n * (size_t)m->channels, 0, (size_t)(frames - n) * (size_t)m->channels * sizeof(int16_t));
        n = frames;
    }
    SDL_UnlockMutex(m->lock);
    return n;
}

/* one Opus packet into the ring; `drop` frames at its end are cut (the file's end padding) */
static void DecodeSound(Movie *m, const unsigned char *data, size_t size, int drop)
{
    int16_t pcm[OPUS_MAX_FRAMES * 2];
    int frames, first, i;

    frames = opus_decode(m->opus, data, (opus_int32)size, pcm, OPUS_MAX_FRAMES, 0);
    if (frames <= 0)
        return;
    frames -= drop < frames ? drop : frames;
    first = m->skip < frames ? m->skip : frames;
    m->skip -= first;
    SDL_LockMutex(m->lock);
    for (i = first; i < frames && m->ringWrite - m->ringRead < m->ringFrames; i++) {
        uint32_t at = (uint32_t)(m->ringWrite % m->ringFrames);

        memcpy(m->ring + (size_t)at * (size_t)m->channels, pcm + (size_t)i * (size_t)m->channels,
               (size_t)m->channels * sizeof(int16_t));
        m->ringWrite++;
    }
    SDL_UnlockMutex(m->lock);
}

/* ---- reading the file ---- */

/* one packet: sound decoded, video queued. 0 at the end of the file (or on an error). */
static int ReadPacket(Movie *m)
{
    nestegg_packet *packet;
    unsigned int track, count, i;
    unsigned char *data;
    size_t size;
    uint64_t time = 0;

    if (m->demuxDone)
        return 0;
    if (nestegg_read_packet(m->demux, &packet) != 1) {
        m->demuxDone = 1;
        return 0;
    }
    if (nestegg_packet_track(packet, &track) == 0 && nestegg_packet_count(packet, &count) == 0) {
        nestegg_packet_tstamp(packet, &time);
        for (i = 0; i < count; i++) {
            if (nestegg_packet_data(packet, i, &data, &size) != 0)
                continue;
            if ((int)track == m->audioTrack) {
                int64_t padding = 0;

                nestegg_packet_discard_padding(packet, &padding);
                DecodeSound(m, data, size, padding > 0 ? (int)(padding * (int64_t)OPUS_RATE / 1000000000) : 0);
            } else if ((int)track == m->videoTrack) {
                if (m->queueCount == m->queueSize) {
                    int newSize = m->queueSize == 0 ? 16 : m->queueSize * 2;
                    VideoPacket *grown = (VideoPacket *)realloc(m->queue, (size_t)newSize * sizeof(VideoPacket));

                    if (grown == NULL)
                        continue;
                    m->queue = grown;
                    m->queueSize = newSize;
                }
                m->queue[m->queueCount].data = (uint8_t *)malloc(size);
                if (m->queue[m->queueCount].data == NULL)
                    continue;
                memcpy(m->queue[m->queueCount].data, data, size);
                m->queue[m->queueCount].size = size;
                m->queue[m->queueCount].time = time;
                m->queueCount++;
            }
        }
    }
    nestegg_free_packet(packet);
    return 1;
}

/* ---- pictures ---- */

/* the next picture into m->pic; 0 when the movie has no more */
static int NextPicture(Movie *m)
{
    int r;

    for (;;) {
        if (m->sending.sz == 0 && m->queueCount > 0) {
            VideoPacket p = m->queue[0];
            uint8_t *to;

            memmove(m->queue, m->queue + 1, (size_t)(m->queueCount - 1) * sizeof(VideoPacket));
            m->queueCount--;
            to = dav1d_data_create(&m->sending, p.size);
            if (to != NULL) {
                memcpy(to, p.data, p.size);
                m->sending.m.timestamp = (int64_t)p.time;
            }
            free(p.data);
        }
        if (m->sending.sz > 0) {
            r = dav1d_send_data(m->dav1d, &m->sending);
            if (r < 0 && r != DAV1D_ERR(EAGAIN))
                dav1d_data_unref(&m->sending);   /* a packet dav1d refuses is dropped */
        }
        r = dav1d_get_picture(m->dav1d, &m->pic);
        if (r == 0)
            return 1;
        if (r != DAV1D_ERR(EAGAIN))
            return 0;
        if (m->sending.sz > 0 || m->queueCount > 0)
            continue;
        if (!ReadPacket(m) && m->queueCount == 0) {
            /* the end of the file: what dav1d still holds */
            return dav1d_get_picture(m->dav1d, &m->pic) == 0;
        }
    }
}

static uint8_t Clamp(int v)
{
    return (uint8_t)(v < 0 ? 0 : v > 255 ? 255 : v);
}

/* the picture's YUV to the 640 x 480 RGBA picture, doubled, left at 0, its middle at the middle */
static void DrawPicture(Movie *m)
{
    const Dav1dPicture *p = &m->pic;
    int w = p->p.w, h = p->p.h;
    int shift = p->p.bpc - 8;
    int ssx = p->p.layout != DAV1D_PIXEL_LAYOUT_I444;
    int ssy = p->p.layout == DAV1D_PIXEL_LAYOUT_I420;
    int grey = p->p.layout == DAV1D_PIXEL_LAYOUT_I400;
    int full = p->seq_hdr != NULL && p->seq_hdr->color_range;
    int bt709 = p->seq_hdr != NULL && p->seq_hdr->mtrx == DAV1D_MC_BT709;
    /* 16.16 fixed point: limited range (16..235 / 16..240) or full range, BT.601 or BT.709 */
    int ky = full ? 65536 : 76309;
    int krv = bt709 ? (full ? 103206 : 117489) : (full ? 91881 : 104597);
    int kgu = bt709 ? (full ? 12276 : 13975) : (full ? 22554 : 25675);
    int kgv = bt709 ? (full ? 30679 : 34925) : (full ? 46802 : 53279);
    int kbu = bt709 ? (full ? 121609 : 138438) : (full ? 116130 : 132201);
    int top = MOVIE_H / 2 - h;
    int x, y;

    memset(m->rgba, 0, (size_t)MOVIE_W * MOVIE_H * sizeof(uint32_t));
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            int yy, u, v, r, g, b, dy, dx;
            uint32_t px;

            if (shift == 0) {
                yy = ((const uint8_t *)p->data[0])[y * p->stride[0] + x];
                u = grey ? 128 : ((const uint8_t *)p->data[1])[(y >> ssy) * p->stride[1] + (x >> ssx)];
                v = grey ? 128 : ((const uint8_t *)p->data[2])[(y >> ssy) * p->stride[1] + (x >> ssx)];
            } else {
                yy = ((const uint16_t *)p->data[0])[y * (p->stride[0] / 2) + x] >> shift;
                u = grey ? 128 : ((const uint16_t *)p->data[1])[(y >> ssy) * (p->stride[1] / 2) + (x >> ssx)] >> shift;
                v = grey ? 128 : ((const uint16_t *)p->data[2])[(y >> ssy) * (p->stride[1] / 2) + (x >> ssx)] >> shift;
            }
            yy = (yy - (full ? 0 : 16)) * ky;
            u -= 128;
            v -= 128;
            r = Clamp((yy + krv * v + 32768) >> 16);
            g = Clamp((yy - kgu * u - kgv * v + 32768) >> 16);
            b = Clamp((yy + kbu * u + 32768) >> 16);
            px = (uint32_t)r | (uint32_t)g << 8 | (uint32_t)b << 16 | 0xff000000u;
            for (dy = 0; dy < 2; dy++) {
                int ty = top + 2 * y + dy;

                if (ty < 0 || ty >= MOVIE_H)
                    continue;
                for (dx = 0; dx < 2; dx++) {
                    int tx = 2 * x + dx;

                    if (tx < MOVIE_W)
                        m->rgba[(size_t)ty * MOVIE_W + (size_t)tx] = px;
                }
            }
        }
    }
    Pic_ShowRgba(m->rgba, MOVIE_W, MOVIE_H);
}

/* ---- the player ---- */

static int OpenSound(Movie *m, unsigned int track)
{
    unsigned char *head;
    size_t size;
    int error = 0;
    int16_t gain;

    /* OpusHead: "OpusHead", version, channels, pre-skip, rate, gain, mapping family */
    if (nestegg_track_codec_data(m->demux, track, 0, &head, &size) != 0 || size < 19 || memcmp(head, "OpusHead", 8) != 0)
        return 0;
    m->channels = head[9];
    if (m->channels < 1 || m->channels > 2 || head[18] != 0)
        return 0;   /* only the mono and stereo files the game has */
    m->skip = head[10] | head[11] << 8;
    gain = (int16_t)(head[16] | head[17] << 8);
    m->opus = opus_decoder_create((opus_int32)OPUS_RATE, m->channels, &error);
    if (m->opus == NULL)
        return 0;
    if (gain != 0)
        opus_decoder_ctl(m->opus, OPUS_SET_GAIN(gain));
    m->ringFrames = OPUS_RATE * RING_SECONDS;
    m->ring = (int16_t *)malloc((size_t)m->ringFrames * (size_t)m->channels * sizeof(int16_t));
    m->lock = SDL_CreateMutex();
    if (m->ring == NULL || m->lock == NULL)
        return 0;
    m->audioTrack = (int)track;
    return 1;
}

Movie *Movie_Open(const char *path)
{
    Movie *m;
    nestegg_io io;
    unsigned int tracks, t;
    Dav1dSettings settings;

    m = (Movie *)calloc(1, sizeof(Movie));
    if (m == NULL)
        return NULL;
    m->videoTrack = -1;
    m->audioTrack = -1;
    m->file = fopen(path, "rb");
    if (m->file == NULL) {
        DebugPrintf("Movie: no file %s\n", path);
        Movie_Close(m);
        return NULL;
    }
    io.read = FileRead;
    io.seek = FileSeek;
    io.tell = FileTell;
    io.userdata = m->file;
    if (nestegg_init(&m->demux, io, NULL, -1) != 0 || nestegg_track_count(m->demux, &tracks) != 0) {
        DebugPrintf("Movie: %s is not a WebM file\n", path);
        m->demux = NULL;
        Movie_Close(m);
        return NULL;
    }
    for (t = 0; t < tracks; t++) {
        int type = nestegg_track_type(m->demux, t);
        int codec = nestegg_track_codec_id(m->demux, t);

        if (type == NESTEGG_TRACK_VIDEO && codec == NESTEGG_CODEC_AV1 && m->videoTrack < 0)
            m->videoTrack = (int)t;
        else if (type == NESTEGG_TRACK_AUDIO && codec == NESTEGG_CODEC_OPUS && m->audioTrack < 0 && Audio_IsOpen())
            OpenSound(m, t);
    }
    if (m->videoTrack < 0) {
        DebugPrintf("Movie: %s has no AV1 video\n", path);
        Movie_Close(m);
        return NULL;
    }
    dav1d_default_settings(&settings);
    settings.n_threads = 2;
    settings.max_frame_delay = 1;
    if (dav1d_open(&m->dav1d, &settings) != 0) {
        m->dav1d = NULL;
        Movie_Close(m);
        return NULL;
    }
    m->rgba = (uint32_t *)malloc((size_t)MOVIE_W * MOVIE_H * sizeof(uint32_t));
    if (m->rgba == NULL) {
        Movie_Close(m);
        return NULL;
    }
    DebugPrintf("Movie: playing %s (%s)\n", path, m->audioTrack >= 0 ? "with sound" : "no sound");
    return m;
}

void Movie_Play(Movie *m, int (*keepGoing)(void *user), void *user)
{
    uint64_t start;
    int64_t clockNs;

    if (m == NULL)
        return;
    /* the sound decoded ahead before it starts */
    while (m->audioTrack >= 0 && !m->demuxDone && RingBuffered(m) < AHEAD_FRAMES)
        ReadPacket(m);
    if (m->audioTrack >= 0) {
        m->voice = Audio_StreamCreate(OPUS_RATE, (uint32_t)m->channels, FillFromRing, m);
        if (m->voice != NULL)
            Audio_VoicePlay(m->voice, 0);
    }
    start = SDL_GetTicksNS();
    for (;;) {
        if (keepGoing != NULL && !keepGoing(user))
            break;
        if (!m->picReady) {
            m->picReady = NextPicture(m);
            if (!m->picReady) {
                /* the pictures are over: the sound to its end */
                if (m->voice == NULL || !Audio_VoiceIsPlaying(m->voice))
                    break;
                SDL_Delay(5);
                continue;
            }
        }
        while (m->audioTrack >= 0 && !m->demuxDone && RingBuffered(m) < AHEAD_FRAMES)
            ReadPacket(m);
        clockNs = (int64_t)(SDL_GetTicksNS() - start);
        if (clockNs >= m->pic.m.timestamp) {
            DrawPicture(m);
            dav1d_picture_unref(&m->pic);
            m->picReady = 0;
        } else {
            SDL_Delay(2);
        }
    }
    if (m->voice != NULL)
        Audio_VoiceStop(m->voice);
}

void Movie_Close(Movie *m)
{
    int i;

    if (m == NULL)
        return;
    if (m->voice != NULL)
        Audio_VoiceDestroy(m->voice);   /* off the mixer before the ring goes */
    if (m->picReady)
        dav1d_picture_unref(&m->pic);
    if (m->sending.sz > 0)
        dav1d_data_unref(&m->sending);
    if (m->dav1d != NULL)
        dav1d_close(&m->dav1d);
    for (i = 0; i < m->queueCount; i++)
        free(m->queue[i].data);
    free(m->queue);
    if (m->opus != NULL)
        opus_decoder_destroy(m->opus);
    if (m->lock != NULL)
        SDL_DestroyMutex(m->lock);
    free(m->ring);
    if (m->demux != NULL)
        nestegg_destroy(m->demux);
    if (m->file != NULL)
        fclose(m->file);
    free(m->rgba);
    free(m);
}
