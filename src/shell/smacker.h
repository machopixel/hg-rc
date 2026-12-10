/*
 * A Smacker (.SMK) video decoder, written for the new shell from the format's public description (MultimediaWiki,
 * "Smacker", wiki.multimedia.cx/index.php/Smacker); no other decoder's code was used. Portable C++17, no system
 * headers.
 *
 * SmackerDecoder reads a file (from memory or from disk) and decodes its frames: the palette chunk into a 256-colour
 * 8-bit RGB palette and the video into 8-bit colour indices, written straight into the caller's buffer (Smacker
 * frames change the picture before them: void blocks leave the buffer's pixels as they are), or, for the shell's
 * 32-bit picture, each index written as its colour from a caller's 256-colour table. Audio is not decoded:
 * none of the game's 16 animations has a sound track.
 *
 * SmackPlayer gives the SMACKW32.DLL calls 1.2's shell made (SmackOpen, SmackToBuffer, SmackWait, SmackDoFrame,
 * SmackToBufferRect, SmackNextFrame, SmackGoto, SmackClose) on top of the decoder, with RAD's frame timing.
 */
#ifndef HG_SHELL_SMACKER_H
#define HG_SHELL_SMACKER_H

#include <cstddef>
#include <cstdint>
#include <vector>

class SmackerDecoder {
public:
    SmackerDecoder();
    ~SmackerDecoder();

    /* "Container Format": the header, the frame sizes and types and the Huffman trees read; the data is copied.
       0 when the data is not a Smacker file (or is cut short). */
    int OpenMemory(const uint8_t *data, size_t size);
    int OpenFile(const char *path);
    void Close();
    int IsOpen() const { return m_open; }

    int Version() const { return m_version; }         /* 2 (SMK2) or 4 (SMK4) */
    uint32_t Width() const { return m_width; }
    uint32_t Height() const { return m_height; }
    uint32_t Frames() const { return m_frames; }        /* the logical frames (no ring frame) */
    uint32_t PhysicalFrames() const { return m_frames + (m_flags & 1); }
    uint32_t Flags() const { return m_flags; }          /* "Header": 1 ring frame, 2 Y-interlaced, 4 Y-doubled */
    int32_t FrameRate() const { return m_frameRate; }
    /* the frame time in 1/100 ms: FrameRate milliseconds when positive, -FrameRate hundredths of a millisecond when
       negative, 0 (meaning 10 frames a second) when 0 */
    uint32_t FramePeriod() const;
    uint32_t AudioRate(int track) const { return m_audioRate[track]; }
    int FrameIsKey(uint32_t frame) const;
    uint8_t FrameType(uint32_t frame) const;

    /* "Palette Chunk": the palette set back to black (as before the first frame) */
    void ResetPalette();
    /* "Palette Chunk": frame's palette changes (if it has any) applied to the palette */
    void ApplyPalette(uint32_t frame);
    /* "Unpacking Video": frame's blocks drawn into dest (Width x Height pixels, pitch bytes a row) */
    void DecodeVideo(uint32_t frame, uint8_t *dest, int pitch);
    /* the same into a 32-bit picture (pitch pixels a row), each index written as colours[index] (the shell's screen
       palette) */
    void DecodeVideoRgba(uint32_t frame, uint32_t *dest, int pitch, const uint32_t *colours);
    /* both, in the file's order */
    void DecodeFrame(uint32_t frame, uint8_t *dest, int pitch);
    /* 256 colours of red, green, blue (0 .. 255) */
    const uint8_t *Palette() const { return m_palette; }

private:
    struct BitReader;
    /* "Packed Huffman Trees": a tree of 8-bit leaves */
    struct Tree8 {
        std::vector<int32_t> nodes;    /* per node: child 0, child 1 (-1 for a leaf), value */
        int Read(BitReader &bits);
        uint32_t Decode(BitReader &bits) const;
    };
    /* "Optimized Compression": a tree of 16-bit leaves, with its three recent-value leaves */
    struct BigTree {
        std::vector<int32_t> nodes;    /* per node: child 0, child 1 (-1 for a leaf), value or ~slot */
        uint16_t recent[3];
        int Read(BitReader &bits);
        void Reset() { recent[0] = recent[1] = recent[2] = 0; }
        uint32_t Decode(BitReader &bits);
    };

    const uint8_t *FrameData(uint32_t frame, uint32_t *size) const;
    /* DecodeVideo's blocks, written as indices into dest or as colours into destRgba */
    void DecodeBlocks(uint32_t frame, uint8_t *dest, uint32_t *destRgba, int pitch, const uint32_t *table);

    std::vector<uint8_t> m_data;
    int m_open;
    int m_version;
    uint32_t m_width, m_height, m_frames, m_flags;
    int32_t m_frameRate;
    uint32_t m_audioRate[7];
    std::vector<uint32_t> m_frameSizes;
    std::vector<uint32_t> m_frameOffsets;
    std::vector<uint8_t> m_frameTypes;
    BigTree m_mmap, m_mclr, m_full, m_type;
    uint8_t m_palette[256 * 3];
};

class SmackPlayer {
public:
    /* SMACKW32 SmackOpen (ordinal 14): a file in memory; nullptr when it is not a Smacker file. The first frame is
       made ready (its palette applied). */
    static SmackPlayer *Open(const uint8_t *data, size_t size);
    /* SMACKW32 SmackClose (ordinal 18) */
    void Close();

    uint32_t Frames() const { return m_decoder.Frames(); }   /* Smack +0x0c */
    uint32_t FrameNum() const { return m_frameNum; }         /* Smack +0x374 */
    uint32_t Width() const { return m_decoder.Width(); }
    uint32_t Height() const { return m_decoder.Height(); }

    /* SMACKW32 SmackToBuffer (ordinal 23): the frames are decoded into buffer at (left, top), pitch bytes a row
       (destHeight is used only by upside-down buffers, which 1.2 never asked for: flags 0) */
    void ToBuffer(int left, int top, int pitch, int destHeight, uint8_t *buffer);
    /* the same into a 32-bit buffer (pitch pixels a row): each index written as colours[index], the table read as
       each frame is drawn (the shell's picture and screen palette) */
    void ToBuffer(int left, int top, int pitch, int destHeight, uint32_t *buffer, const uint32_t *colours);
    /* SMACKW32 SmackWait (ordinal 32): nonzero while the current frame's time has not come (nowMs: the clock) */
    int Wait(uint32_t nowMs);
    /* SMACKW32 SmackDoFrame (ordinal 19): the current frame decoded into the buffer */
    void DoFrame();
    /* SMACKW32 SmackToBufferRect (ordinal 28): nonzero once after a SmackDoFrame (the rectangle changed) */
    int ToBufferRect();
    /* SMACKW32 SmackNextFrame (ordinal 21): on to the next frame (after the last: back to the first) */
    void NextFrame();
    /* SMACKW32 SmackGoto (ordinal 27): to frame (only 0 is asked for by 1.2) */
    void Goto(uint32_t frame);

private:
    SmackPlayer();
    void Prepare();     /* SMACKW32's frame start (0x4059f0): the palette applied, the "waited" flag cleared */
    void Seek();        /* SMACKW32's seek (0x405d80): at frame 0 the palette is set back to black */

    SmackerDecoder m_decoder;
    uint32_t m_frameNum;    /* +0x374 */
    uint8_t *m_buffer;      /* +0x3b0: the buffer (SmackToBuffer), its first pixel */
    uint32_t *m_bufferRgba; /* the port's: a 32-bit buffer's first pixel (then m_buffer is null) */
    const uint32_t *m_colours; /* the port's: the 32-bit buffer's colour table */
    int m_pitch;
    int m_rects;            /* +0x3f4: the frame's rectangle not yet given by SmackToBufferRect */
    int m_waited;           /* +0x408: SmackWait let the current frame go */
    uint32_t m_due;         /* +0x40c: when the next frame is due, in 1/100 ms (0xffffffff: not started) */
    uint32_t m_period;      /* +0x410: the frame time in 1/100 ms */
};

#endif
