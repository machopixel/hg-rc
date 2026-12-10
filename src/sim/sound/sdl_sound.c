#include "sdl_sound.h"
#include "../debug/replay.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../gear/sound_pan.h"
#include "mono_show.h"
#include "../ai/entry_collect.h"
#include "../gear/obj_tree.h"
#include "../gear/model_set.h"
#include "../world/model_level.h"
#include "../hud/ai_choose.h"
#include "../files/node_set.h"
#include "../world/str_compare.h"
#include "../hud/cache_load.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "../data/settings.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/view9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "../debug/debug_log_2.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "sound_clear.h"
#include "sound_error.h"
#include "sound_pan.h"
#include "../util/math_atan.h"
#include "../util/mem_find.h"
static const float g_soundQuarterTurn = 90.0f;  /* 90.0, added to the camera's +0xc angle (was 0x10111498) */

#define SND_VOICE(i) (g_soundState->voice[(i)].voice)

// FUNCTION: HGSIM 0x10039708
void __cdecl SndSdl_10039708(AudioVoice *voice, uint32_t rate)
{
    if (voice != 0)
        Audio_VoiceSetRate(voice, rate);    /* was SetFrequency */
}

// FUNCTION: HGSIM 0x1003a327
void __cdecl SndSdl_1003a327(void)
{
    uint32_t i;

    for (i = 0; i < g_soundState->count; i++) {
        if (g_soundState->state[i] != 0 && g_soundState->data[i] != 0) {
            uint32_t status = Replay_Value('V', Audio_VoiceGetStatus(SND_VOICE(i)));      /* was GetStatus */

            g_soundState->state[i] = (status & AUDIO_STATUS_LOOPING) == 0 ? 5 : 4;
            Audio_VoiceStop(SND_VOICE(i));                              /* was Stop */
        }
    }
    g_soundOn = 1;
}

// FUNCTION: HGSIM 0x1003a402
void __cdecl SndSdl_1003a402(void)
{
    uint32_t i;

    for (i = 0; i < g_soundState->count; i++) {
        if (g_soundState->state[i] != 0 && g_soundState->data[i] != 0 && (g_soundState->state[i] == 5 || g_soundState->state[i] == 4)) {
            (void)Replay_Value('V', Audio_VoiceGetStatus(SND_VOICE(i)));   /* was GetStatus; the original ignores the answer */
            if (g_soundState->state[i] == 4)
                Audio_VoicePlay(SND_VOICE(i), 1);       /* was Play(0, 0, DSBPLAY_LOOPING) */
            else
                Audio_VoicePlay(SND_VOICE(i), 0);       /* was Play(0, 0, 0) */
            g_soundState->state[i] = 1;
        }
    }
    g_soundOn = 0;
}

// FUNCTION: HGSIM 0x10039931
void __cdecl SndSdl_10039931(int idx, UnitPtr unit)
{
    GearPtr rec;

    (void)idx;
    if (g_soundState == 0 || g_soundState->listener3d == 0 || unit == 0)
        return;
    rec = unit->gearRec;
    g_sound3dBuffer.position[0] = unit->posX.f32;
    g_sound3dBuffer.position[1] = unit->posY.f32;
    g_sound3dBuffer.position[2] = unit->posZ.f32;
    g_sound3dBuffer.velocity[0] = rec->at548.f32;
    g_sound3dBuffer.velocity[1] = rec->at54c.f32;
    g_sound3dBuffer.velocity[2] = rec->at550.f32;
    /* was the 3D buffer's SetAllParameters(block 0x109e3720): no SDL3 counterpart */
}

// FUNCTION: HGSIM 0x100397e7
void __cdecl SndSdl_100397e7(void)
{
    GearPtr rec = UNIT(g_playerSelf)->gearRec;

    if (g_soundState == 0 || g_soundState->listener3d == 0)
        return;
    g_sound3dListener.position[0] = g_camera->x;
    g_sound3dListener.position[1] = g_camera->y;
    g_sound3dListener.position[2] = g_camera->z;
    g_sound3dListener.velocity[0] = rec->at548.f32;
    g_sound3dListener.velocity[1] = rec->at54c.f32;
    g_sound3dListener.velocity[2] = rec->at550.f32;
    g_sound3dListener.front[0] = Math_SinTable(g_camera->rot[0]);
    g_sound3dListener.front[1] = 0.0f;
    g_sound3dListener.front[2] =
        Math_SinTable((float)((double)g_camera->rot[0] +
                             (double)g_soundQuarterTurn));
    g_sound3dListener.top[0] = 0.0f;
    g_sound3dListener.top[1] = 1.0f;
    g_sound3dListener.top[2] = 0.0f;
    /* was the 3D listener's SetAllParameters(block 0x109e36e0) and CommitDeferredSettings: no SDL3 counterpart */
}

/* 1.2's release of a finished voice: Release until the reference count is 0 (DirectSound buffers made by
 * DuplicateSoundBuffer share one). An audio.h voice has a single owner, so it is gone after one destroy. */
#define SNDSDL_RELEASE_REFS 1
#define SNDSDL_RELEASE_ALL(voice)                                                                                 \
    do {                                                                                                          \
        int32_t refs = SNDSDL_RELEASE_REFS;                                                                       \
        while (refs > 0) {                                                                                        \
            Audio_VoiceDestroy(voice);  /* was Release */                                                         \
            refs--;                     /* the count Release returns: 0 after the one owner */                    \
        }                                                                                                         \
    } while (0)

// FUNCTION: HGSIM 0x10039c00
int __cdecl SndSdl_10039c00(void)
{
    uint32_t i;

    if (g_soundState == 0 || g_soundDevice == 0)
        return 0;
    if (g_simRunning == 0) {
        if (g_soundOn != 0) {
            SndSdl_1003a402();
            return 1;
        }
    } else if (g_soundOn == 0) {
        SndSdl_1003a327();
    }
    if (g_soundState->sound3d != 0) {
        for (i = 0; i < g_soundState->count; i++) {
            if (g_soundState->state[i] != 0 && g_soundState->data[i] != 0 && g_soundState->state[i] == 1) {
                if ((uint32_t)g_soundState->kind[i] == 2)
                    SndSdl_10039931((int)i, g_soundState->unit[i]);
                else
                    Audio_VoiceSetVolume(SND_VOICE(i), g_soundState->volume[i]);   /* was SetVolume */
            }
        }
        SndSdl_100397e7();
    }
    for (i = 0; i < g_soundState->count; i++) {
        AudioVoice *voice;

        if (g_soundState->state[i] == 0 || g_soundState->data[i] == 0)
            continue;
        voice = SND_VOICE(i);
        switch (g_soundState->state[i]) {
        case 1:
            if (g_soundState->sound3d == 0) {
                int32_t hr = Audio_VoiceSetVolume(voice, g_soundState->volume[i]);   /* was SetVolume */

                if (hr < 0)
                    Sound_ErrorName(hr);
            }
            /* the original names a failure of Play too; Audio_VoicePlay cannot fail */
            if ((g_soundState->mode[i].word & 0x2000) != 0)
                Audio_VoicePlay(voice, 1);                                          /* was Play, looping */
            else
                Audio_VoicePlay(voice, 0);                                          /* was Play */
            g_soundState->state[i] = 2;
            break;
        case 2:
            if ((Replay_Value('V', Audio_VoiceGetStatus(voice)) & AUDIO_STATUS_PLAYING) == 0) {      /* was GetStatus */
                SNDSDL_RELEASE_ALL(voice);                                          /* 1.2 0x1002dec9 */
                g_soundState->state[i] = 0;
                g_soundState->id[i] = 0;
                g_soundState->mode[i].word = 0;
                g_soundState->mode[i].flags = 0;
                g_soundState->mode[i].priority = 0;
                if (g_soundState->next[i] >= 0)
                    Sound_StartSlot(0, 0, g_soundState->next[i], 0, 0, (int32_t)g_settings.voiceVolume, 0, 0x5622, -1,
                                 0x150, 1, 0);
                else if ((uint32_t)g_soundState->kind[i] == 1)
                    g_radioQueue.busy = 0;
            } else if (g_soundState->sound3d == 0) {
                if (g_soundState->pan[i] == -1)
                    Audio_VoiceSetPan(voice, Sound_Pan((float)g_soundState->position[i]));   /* was SetPan */
                else
                    Audio_VoiceSetPan(voice, g_soundState->pan[i]);                        /* was SetPan */
            }
            break;
        case 3:
            Audio_VoiceStop(voice);                                                 /* was Stop */
            SNDSDL_RELEASE_ALL(voice);                                              /* 1.2 0x1002e021 */
            g_soundState->state[i] = 0;
            g_soundState->id[i] = 0;
            g_soundState->mode[i].word = 0;
            g_soundState->mode[i].flags = 0;
            g_soundState->mode[i].priority = 0;
            break;
        }
    }
    return 1;
}

// FUNCTION: HGSIM 0x100399f4
int __cdecl SndSdl_100399f4(const void *device, AudioVoice **out, uint32_t *out3d, uint32_t bytes, int kind)
{
    /* was CreateSoundBuffer(device, { 0x14, kind 2 ? 0x20012 : 0xe2, bytes, 0, PCM 1 channel 22050 Hz 8 bits }, out);
     * the control flags (volume, pan, frequency, 3D) need nothing with SDL3 */
    (void)device;
    *out = Audio_VoiceCreate(bytes, 22050, 1, 8);
    if (*out != 0) {
        if (kind != 0)
            *out3d = 0;     /* was QueryInterface for the 3D buffer; SDL3 has none (as the stand-ins answered) */
        return 1;
    }
    *out = 0;
    return 0;
}

typedef uint32_t(__cdecl *SndSdlLoadFn)(const uint8_t *entry, uint32_t kind, int *size);
typedef void *(__cdecl *SndSdlMemcpyFn)(void *dst, const void *src, uint32_t n);

// FUNCTION: HGSIM 0x1000e0d9
int __cdecl SndSdl_1000e0d9(int id, const uint8_t *data, uint32_t flags, uint32_t a4, uint32_t a5, int kind, UnitPtr unit)
{
    int size = 0;
    AudioVoice *voice = 0;
    uint32_t v3d = 0;
    void *p1, *p2;
    uint32_t n1, n2;
    uint16_t want = (uint16_t)flags;
    int32_t slot, best;
    const uint8_t *entry;
    uint32_t i;
    int r;

    (void)a4;
    (void)a5;
    if (data != 0)
        id = -1;
    if (id <= 0 && data == 0)
        return -6;
    best = -1;
    slot = -1;
    if (kind == 1 && g_simRunning == 0) {
        if (g_soundState->state[0] != 0)
            return -8;
        slot = 0;
    }
    if (slot == -1) {
        for (i = 1; i < g_soundState->count && slot == -1; i++) {
            if (g_soundState->mode[i].flags != 0) {
                uint16_t w = g_soundState->mode[i].word;

                if ((w & 0x100) != 0 || (w & 0x2000) != 0) {
                    if ((want & 0x100) != 0 && g_soundState->id[i] == id)
                        return -9;
                    continue;
                }
                if ((w & 0x400) != 0 && (want & 0x400) != 0 && g_soundState->id[i] == id)
                    return -10;
                if ((w & 0x200) != 0 && (want & 0x200) != 0 && g_soundState->id[i] == id) {
                    g_soundState->state[i] = 0;
                    g_soundState->mode[i].word = 0;
                }
            }
            if (g_soundState->state[i] == 0)
                slot = (int32_t)i;
            else if ((int32_t)(int8_t)g_soundState->mode[i].priority < (int32_t)(flags & 0xffff))
                best = (int32_t)i;
        }
        if (slot == -1) {
            if (best == -1)
                return -8;
            slot = best;
            g_soundState->state[slot] = 0;
        }
    }
    entry = Sound_NameText(id);
    if (data != 0) {
        g_soundState->data[slot] = data;
    } else {
        g_soundState->data[slot] =
            ((const uint8_t *)Cache_Load((char *)(entry), (char *)FILE_EXT(FX_WAV), (uint32_t *)(&size)));
        if (g_soundState->data[slot] == 0)
            return -6;
    }
    Mem_FindMarker(&g_soundState->data[slot], &size);
    if (SndSdl_100399f4(g_soundDevice, &voice, &v3d, (uint32_t)size, kind) != 0) {   /* 1.2 0x10007f0e */
        /* was Lock; it always gives the clip memory of a voice just made */
        r = Audio_VoiceLock(voice, 0, (uint32_t)size, &p1, &n1, &p2, &n2, 0);
        if (r != 0)
            Sound_ErrorName(r);
        Mem_Move(p1, g_soundState->data[slot],
                                            (uint32_t)size);
        Audio_VoiceUnlock(voice, p1, n1, p2, n2);   /* was Unlock */
        r = 0;
    }
    Name_Release((const uint32_t *)entry, (const char *)FILE_EXT(FX_WAV));
    g_soundState->voice[slot].voice = voice;
    g_soundState->voice3d[slot] = v3d;
    g_soundState->unit[slot] = unit;
    g_soundState->state[slot] = 1;
    g_soundState->mode[slot].word = want;
    g_soundState->id[slot] = id;
    g_soundState->kind[slot] = kind;
    return slot;
}

uint8_t SndSdl_Device[16];

// FUNCTION: HGSIM 0x1003a0e4
int __cdecl SndSdl_1003a0e4(void **device, uint32_t window)
{
    (void)window;
    g_soundState->started = 0;
    /* was CoInitialize, the Aureal A3D object (CoCreateInstance and Initialize) and, without A3D,
     * DirectSoundCreate; SDL3 is opened in their place, so A3D is never used */
    if (!Audio_Open()) {
        Debug_LogNone();     /* the original's "no DirectSound" message (empty log function) */
        return -12;
    }
    *device = SndSdl_Device;
    /* was SetCooperativeLevel(*device, window, 3) with Sound_ErrorName and the shutdown 0x1003a548 on failure:
     * SDL3 has no counterpart (and nothing that can fail there) */
    /* 1.2 (0x1002e286) then always makes the primary buffer (with 3D control when HGSND.CFG's 3D word
     * [[0x1015d1b8] + 0x40] is set; "return 1" with a message when that fails), creates its music stream
     * ([0x10131310] = 0x1002e918(device)) and sets the primary format to 22050 Hz 16-bit stereo for the music
     * (a message when that fails). SDL3 has no primary buffer: our mix format is fixed (48000 Hz float stereo,
     * audio_sdl3.c) and the music player needs nothing made here (platform/music.h; Music_Close in Sound_Shutdown). */
    /* was, with the 3D word, the listener of that primary buffer (block +8 / +0xc), SetSpeakerConfig and
     * Sound_Reset3d: SDL3 has no 3D, so the 3D flag stays off as when HGSND.CFG turns 3D off (every shipped config) */
    g_soundState->sound3d = 0;
    g_soundState->started = 1;
    return 1;
}

// FUNCTION: HGSIM 0x1003a548
int __cdecl SndSdl_1003a548(void **device)
{
    if (*device == 0)
        return 1;
    /* the music stream is closed before this, in Sound_Shutdown (1.2 0x1002e0a6) */
    Audio_Close();         /* was the DirectSound object's Release */
    *device = 0;
    /* CoUninitialize went with CoInitialize (sound start) */
    return 1;
}