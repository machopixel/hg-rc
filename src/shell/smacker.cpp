/*
 * The Smacker decoder (smacker.h), written from the format's description on MultimediaWiki ("Smacker"); each part
 * names the section of that page it implements. ffmpeg was used only as an outside program to check the output.
 */
#include <cstdio>
#include <cstring>

#include "smacker.h"

namespace {

uint32_t Read32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

/* "Palette Chunk": the 6-bit to 8-bit colour table */
const uint8_t kPalMap[64] = {
    0x00, 0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C,
    0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C,
    0x41, 0x45, 0x49, 0x4D, 0x51, 0x55, 0x59, 0x5D,
    0x61, 0x65, 0x69, 0x6D, 0x71, 0x75, 0x79, 0x7D,
    0x82, 0x86, 0x8A, 0x8E, 0x92, 0x96, 0x9A, 0x9E,
    0xA2, 0xA6, 0xAA, 0xAE, 0xB2, 0xB6, 0xBA, 0xBE,
    0xC3, 0xC7, 0xCB, 0xCF, 0xD3, 0xD7, 0xDB, 0xDF,
    0xE3, 0xE7, 0xEB, 0xEF, 0xF3, 0xF7, 0xFB, 0xFF
};

/* "Block Types": the chain lengths of the type descriptor's bits 7..2 */
const uint32_t kChainSizes[64] = {
    1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15,  16,
    17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31,  32,
    33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,  48,
    49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 128, 256, 512, 1024, 2048
};

/* a tree may have at most this many nodes (a full 16-bit tree has 2 * 65536 - 1); more means a broken file */
const size_t kMaxNodes = 3 * 65536;

}

/* "Bit Streams": bits taken from the low bit of each byte up; past the end every bit reads as 0 */
struct SmackerDecoder::BitReader {
    const uint8_t *data;
    size_t size;
    size_t pos;     /* in bits */

    BitReader(const uint8_t *d, size_t s) : data(d), size(s), pos(0) {}
    int Ended() const { return pos >= size * 8; }
    uint32_t Bit()
    {
        uint32_t bit = 0;

        if (pos < size * 8)
            bit = data[pos >> 3] >> (pos & 7) & 1;
        pos++;
        return bit;
    }
    uint32_t Bits(int n)
    {
        uint32_t value = 0;

        for (int i = 0; i < n; i++)
            value |= Bit() << i;
        return value;
    }
};

/*
 * "Packed Huffman Trees" / "Reconstructing the Tree": the tree's tag bit, then the nodes depth first, each a flag
 * bit (1 a node: its '0' branch follows, then its '1' branch; 0 a leaf: 8 bits of value follow), and one closing
 * bit. A tree whose tag is 0 is empty: every value read from it is 0 and takes no bits. The nodes are walked without
 * recursion: the '1' branches still to be read wait on a stack. 0 for a broken tree.
 */
int SmackerDecoder::Tree8::Read(BitReader &bits)
{
    std::vector<int32_t> pending;
    int32_t current;

    nodes.clear();
    if (!bits.Bit())
        return 1;
    nodes.insert(nodes.end(), {-1, -1, 0});
    current = 0;
    for (;;) {
        if (bits.Ended() || nodes.size() / 3 > kMaxNodes)
            return 0;
        if (bits.Bit()) {
            int32_t zero = (int32_t)(nodes.size() / 3);

            nodes.insert(nodes.end(), {-1, -1, 0, -1, -1, 0});
            nodes[current * 3] = zero;
            nodes[current * 3 + 1] = zero + 1;
            pending.push_back(zero + 1);
            current = zero;
            continue;
        }
        nodes[current * 3 + 2] = (int32_t)bits.Bits(8);
        if (pending.empty())
            break;
        current = pending.back();
        pending.pop_back();
    }
    bits.Bit();     /* the closing bit */
    return 1;
}

/* "Unpacking Data Using Huffman Trees": a bit per branch from the top down to a leaf */
uint32_t SmackerDecoder::Tree8::Decode(BitReader &bits) const
{
    int32_t node = 0;

    if (nodes.empty())
        return 0;
    while (nodes[node * 3] >= 0)
        node = nodes[node * 3 + (bits.Bit() ? 1 : 0)];
    return (uint32_t)nodes[node * 3 + 2];
}

/*
 * "Optimized Compression": the tag bit, the low-byte tree, the high-byte tree, the three 16-bit marker values, then
 * the tree as above with each leaf's value read as a low byte and a high byte through the two small trees. A leaf
 * equal to marker k (the first that matches) becomes the leaf of recent value k. One closing bit, as for the small
 * trees. A tree whose tag is 0 is empty (every value 0).
 */
int SmackerDecoder::BigTree::Read(BitReader &bits)
{
    Tree8 low, high;
    uint32_t markers[3];
    std::vector<int32_t> pending;
    int32_t current;

    nodes.clear();
    Reset();
    if (!bits.Bit())
        return 1;
    if (!low.Read(bits) || !high.Read(bits))
        return 0;
    for (int i = 0; i < 3; i++)
        markers[i] = bits.Bits(16);
    nodes.insert(nodes.end(), {-1, -1, 0});
    current = 0;
    for (;;) {
        if (bits.Ended() || nodes.size() / 3 > kMaxNodes)
            return 0;
        if (bits.Bit()) {
            int32_t zero = (int32_t)(nodes.size() / 3);

            nodes.insert(nodes.end(), {-1, -1, 0, -1, -1, 0});
            nodes[current * 3] = zero;
            nodes[current * 3 + 1] = zero + 1;
            pending.push_back(zero + 1);
            current = zero;
            continue;
        }
        {
            uint32_t value = low.Decode(bits);

            value |= high.Decode(bits) << 8;
            if (value == markers[0])
                nodes[current * 3 + 2] = ~0;
            else if (value == markers[1])
                nodes[current * 3 + 2] = ~1;
            else if (value == markers[2])
                nodes[current * 3 + 2] = ~2;
            else
                nodes[current * 3 + 2] = (int32_t)value;
        }
        if (pending.empty())
            break;
        current = pending.back();
        pending.pop_back();
    }
    bits.Bit();     /* the closing bit */
    return 1;
}

/*
 * "Unpacking Data Using Huffman Trees": the leaf's value (a recent-value leaf gives that recent value); a value other
 * than the last one moves the recent values down (#1 to #2, #2 to #3) and becomes #1.
 */
uint32_t SmackerDecoder::BigTree::Decode(BitReader &bits)
{
    int32_t node = 0;
    int32_t leaf;
    uint16_t value;

    if (nodes.empty())
        return 0;
    while (nodes[node * 3] >= 0)
        node = nodes[node * 3 + (bits.Bit() ? 1 : 0)];
    leaf = nodes[node * 3 + 2];
    value = leaf < 0 ? recent[~leaf] : (uint16_t)leaf;
    if (value != recent[0]) {
        recent[2] = recent[1];
        recent[1] = recent[0];
        recent[0] = value;
    }
    return value;
}

SmackerDecoder::SmackerDecoder()
{
    m_open = 0;
    Close();
}

SmackerDecoder::~SmackerDecoder()
{
}

void SmackerDecoder::Close()
{
    m_data.clear();
    m_data.shrink_to_fit();
    m_open = 0;
    m_version = 0;
    m_width = m_height = m_frames = m_flags = 0;
    m_frameRate = 0;
    memset(m_audioRate, 0, sizeof(m_audioRate));
    m_frameSizes.clear();
    m_frameOffsets.clear();
    m_frameTypes.clear();
    m_mmap.nodes.clear();
    m_mclr.nodes.clear();
    m_full.nodes.clear();
    m_type.nodes.clear();
    ResetPalette();
}

/*
 * "Container Format" / "Header": the 104-byte header (signature, size, frames, frame rate, flags, audio sizes, the
 * trees' size, the four trees' table sizes, audio rates), the frame sizes (bits 0 and 1 cleared; bit 0 marks a key
 * frame), the frame types, and the four 16-bit trees in the order MMap, MClr, Full, Type ("HuffmanTrees").
 */
int SmackerDecoder::OpenMemory(const uint8_t *data, size_t size)
{
    uint32_t physical;
    size_t pos;
    uint32_t treesSize;

    Close();
    if (data == nullptr || size < 0x68)
        return 0;
    if (memcmp(data, "SMK2", 4) == 0)
        m_version = 2;
    else if (memcmp(data, "SMK4", 4) == 0)
        m_version = 4;
    else
        return 0;
    m_data.assign(data, data + size);
    data = m_data.data();
    m_width = Read32(data + 4);
    m_height = Read32(data + 8);
    m_frames = Read32(data + 0xc);
    m_frameRate = (int32_t)Read32(data + 0x10);
    m_flags = Read32(data + 0x14);
    treesSize = Read32(data + 0x34);
    for (int i = 0; i < 7; i++)
        m_audioRate[i] = Read32(data + 0x48 + i * 4);
    if (m_width == 0 || m_height == 0 || m_width > 0x10000 || m_height > 0x10000 || m_frames > 0x100000) {
        Close();
        return 0;
    }
    physical = PhysicalFrames();
    pos = 0x68;
    if (size - pos < (size_t)physical * 5 || size - pos - (size_t)physical * 5 < treesSize) {
        Close();
        return 0;
    }
    m_frameSizes.resize(physical);
    m_frameTypes.resize(physical);
    for (uint32_t i = 0; i < physical; i++)
        m_frameSizes[i] = Read32(data + pos + i * 4);
    pos += (size_t)physical * 4;
    memcpy(m_frameTypes.data(), data + pos, physical);
    pos += physical;
    {
        BitReader bits(data + pos, treesSize);

        if (!m_mmap.Read(bits) || !m_mclr.Read(bits) || !m_full.Read(bits) || !m_type.Read(bits)) {
            Close();
            return 0;
        }
    }
    pos += treesSize;
    m_frameOffsets.resize(physical);
    for (uint32_t i = 0; i < physical; i++) {
        m_frameOffsets[i] = (uint32_t)pos;
        pos += m_frameSizes[i] & ~3u;
    }
    m_open = 1;
    return 1;
}

int SmackerDecoder::OpenFile(const char *path)
{
    std::vector<uint8_t> data;
    FILE *file;
    long size = 0;
    int ok;

    Close();
    file = fopen(path, "rb");
    if (file == nullptr)
        return 0;
    ok = fseek(file, 0, SEEK_END) == 0 && (size = ftell(file)) > 0 && fseek(file, 0, SEEK_SET) == 0;
    if (ok) {
        data.resize((size_t)size);
        ok = fread(data.data(), 1, data.size(), file) == data.size();
    }
    fclose(file);
    return ok ? OpenMemory(data.data(), data.size()) : 0;
}

/* "Header", FrameRate: positive in milliseconds, negative in hundredths of a millisecond, 0 for 10 frames a second */
uint32_t SmackerDecoder::FramePeriod() const
{
    if (m_frameRate > 0)
        return (uint32_t)m_frameRate * 100;
    if (m_frameRate < 0)
        return (uint32_t)-m_frameRate;
    return 10000;
}

/* "FrameSizes": bit 0 of the size */
int SmackerDecoder::FrameIsKey(uint32_t frame) const
{
    return frame < m_frameSizes.size() ? (int)(m_frameSizes[frame] & 1) : 0;
}

/* "FrameTypes": bit 0 a palette chunk, bits 1 .. 7 the audio tracks 0 .. 6 */
uint8_t SmackerDecoder::FrameType(uint32_t frame) const
{
    return frame < m_frameTypes.size() ? m_frameTypes[frame] : 0;
}

/* "FramesData": the frame's bytes (its size with bits 0 and 1 cleared), cut at the end of the file */
const uint8_t *SmackerDecoder::FrameData(uint32_t frame, uint32_t *size) const
{
    size_t start, length;

    *size = 0;
    if (!m_open || frame >= m_frameOffsets.size())
        return nullptr;
    start = m_frameOffsets[frame];
    length = m_frameSizes[frame] & ~3u;
    if (start > m_data.size())
        return nullptr;
    if (length > m_data.size() - start)
        length = m_data.size() - start;
    *size = (uint32_t)length;
    return m_data.data() + start;
}

void SmackerDecoder::ResetPalette()
{
    memset(m_palette, 0, sizeof(m_palette));
}

/*
 * "Palette Chunk": the length byte (the chunk's size in 4-byte units, itself included), then blocks building the new
 * palette from the start, until 256 colours are made or the chunk ends:
 *   1ccccccc            the next c + 1 colours kept from the previous palette (the same entries);
 *   01cccccc ssssssss   c + 1 colours of the previous palette from entry s;
 *   00rrrrrr 00gggggg 00bbbbbb   one new colour, each 6-bit part widened by the 6-bit to 8-bit table (the page
 *                       names the bytes b, g, r; the first byte is red in ffmpeg's decode, checked on all 16 files).
 * Colours past the made ones keep the previous palette's.
 */
void SmackerDecoder::ApplyPalette(uint32_t frame)
{
    const uint8_t *data;
    uint32_t size, length, pos;
    uint8_t previous[256 * 3];
    uint32_t colour;

    if (!(FrameType(frame) & 1))
        return;
    data = FrameData(frame, &size);
    if (data == nullptr || size == 0)
        return;
    length = data[0] * 4u;
    if (length > size)
        length = size;
    memcpy(previous, m_palette, sizeof(previous));
    pos = 1;
    colour = 0;
    while (colour < 256 && pos < length) {
        uint8_t first = data[pos];

        if (first & 0x80) {
            uint32_t count = (first & 0x7fu) + 1;

            pos += 1;
            colour += count;    /* kept as they are */
        } else if (first & 0x40) {
            uint32_t count = (first & 0x3fu) + 1;
            uint32_t source;

            if (pos + 1 >= length)
                break;
            source = data[pos + 1];
            pos += 2;
            for (uint32_t i = 0; i < count && colour < 256; i++, colour++) {
                uint32_t from = (source + i) & 0xff;

                m_palette[colour * 3] = previous[from * 3];
                m_palette[colour * 3 + 1] = previous[from * 3 + 1];
                m_palette[colour * 3 + 2] = previous[from * 3 + 2];
            }
        } else {
            if (pos + 2 >= length)
                break;
            m_palette[colour * 3] = kPalMap[data[pos] & 0x3f];
            m_palette[colour * 3 + 1] = kPalMap[data[pos + 1] & 0x3f];
            m_palette[colour * 3 + 2] = kPalMap[data[pos + 2] & 0x3f];
            pos += 3;
            colour++;
        }
    }
}

/*
 * "Unpacking Video": the picture in 4x4 blocks, left to right and top to bottom, from the video chunk (what follows
 * the palette chunk and the audio chunks, "FramesData"). Each type descriptor (Type tree) gives a block type (bits
 * 1..0), a chain length (bits 7..2, through the chain-size table) and an extra byte (bits 15..8); the chain's blocks
 * are drawn ("Block Types"):
 *   0 mono: two colours (MClr tree: high byte for set bits, low byte for clear bits) and a 16-bit map (MMap tree),
 *     its bits from the lowest, one per pixel, row by row;
 *   1 full: SMK2 ("v2 Full Block"): per row two values (Full tree), the first for pixels 2 and 3, the second for
 *     pixels 0 and 1 (low byte first); SMK4 ("v4 Full Block"): the chain starts with one or two bits: 1 for double
 *     blocks (one value per two rows: its low byte fills the left 2x2, its high byte the right 2x2), 01 for half
 *     blocks (rows 0 and 2 as v2 rows, rows 1 and 3 copies of the row above), 00 for v2 blocks. (The page reads the
 *     bits the other way round: first bit 0 for v2 blocks, then 0 double, 1 half; the order here is the one ffmpeg
 *     decodes, found with test files.)
 *   2 void: the pixels left as they are;
 *   3 solid: every pixel the extra byte.
 * The recent values of the four trees start at 0 in every frame. The picture has width / 4 blocks a row and
 * height / 4 rows, rounded down (the page says the picture is padded up to whole blocks; SMACKW32.DLL counts width
 * >> 2 blocks a row, and ffmpeg decodes the same way): pixels past them are never written.
 */
void SmackerDecoder::DecodeVideo(uint32_t frame, uint8_t *dest, int pitch)
{
    DecodeBlocks(frame, dest, nullptr, pitch, nullptr);
}

void SmackerDecoder::DecodeVideoRgba(uint32_t frame, uint32_t *dest, int pitch, const uint32_t *colours)
{
    if (colours != nullptr)
        DecodeBlocks(frame, nullptr, dest, pitch, colours);
}

void SmackerDecoder::DecodeBlocks(uint32_t frame, uint8_t *dest, uint32_t *destRgba, int pitch,
                                  const uint32_t *table)
{
    const uint8_t *data;
    uint32_t size, pos, blocksWide, blocksHigh, blocks, block;
    uint8_t type;

    data = FrameData(frame, &size);
    if (data == nullptr || (dest == nullptr && destRgba == nullptr))
        return;
    type = FrameType(frame);
    pos = 0;
    if (type & 1) {
        if (size == 0)
            return;
        pos = data[0] * 4u;
    }
    for (int track = 0; track < 7; track++) {
        if (type & (2 << track)) {
            if (pos + 4 > size)
                return;
            pos += Read32(data + pos);
        }
    }
    if (pos >= size)
        return;
    m_mmap.Reset();
    m_mclr.Reset();
    m_full.Reset();
    m_type.Reset();
    BitReader bits(data + pos, size - pos);
    blocksWide = m_width / 4;
    blocksHigh = m_height / 4;
    blocks = blocksWide * blocksHigh;
    block = 0;
    while (block < blocks) {
        uint32_t descriptor = m_type.Decode(bits);
        uint32_t kind = descriptor & 3;
        uint32_t chain = kChainSizes[(descriptor >> 2) & 0x3f];
        uint8_t extra = (uint8_t)(descriptor >> 8);
        int fullMode = 0;   /* 0 v2 full, 1 double, 2 half */

        if (kind == 1 && m_version == 4) {
            if (bits.Bit())
                fullMode = 1;
            else if (bits.Bit())
                fullMode = 2;
        }
        for (; chain > 0 && block < blocks; chain--, block++) {
            uint32_t bx = (block % blocksWide) * 4, by = (block / blocksWide) * 4;
            uint8_t pixels[16];
            int draw = 1;

            switch (kind) {
            case 0: {
                uint32_t colours = m_mclr.Decode(bits);
                uint32_t map = m_mmap.Decode(bits);
                uint8_t set = (uint8_t)(colours >> 8), clear = (uint8_t)colours;

                for (int i = 0; i < 16; i++)
                    pixels[i] = (map >> i & 1) ? set : clear;
                break;
            }
            case 1:
                if (fullMode == 1) {
                    for (int row = 0; row < 4; row += 2) {
                        uint32_t value = m_full.Decode(bits);

                        for (int r = row; r < row + 2; r++) {
                            pixels[r * 4] = pixels[r * 4 + 1] = (uint8_t)value;
                            pixels[r * 4 + 2] = pixels[r * 4 + 3] = (uint8_t)(value >> 8);
                        }
                    }
                } else {
                    for (int row = 0; row < 4; row++) {
                        uint32_t value;

                        if (fullMode == 2 && (row & 1)) {
                            memcpy(pixels + row * 4, pixels + (row - 1) * 4, 4);
                            continue;
                        }
                        value = m_full.Decode(bits);
                        pixels[row * 4 + 2] = (uint8_t)value;
                        pixels[row * 4 + 3] = (uint8_t)(value >> 8);
                        value = m_full.Decode(bits);
                        pixels[row * 4] = (uint8_t)value;
                        pixels[row * 4 + 1] = (uint8_t)(value >> 8);
                    }
                }
                break;
            case 2:
                draw = 0;
                break;
            default:
                memset(pixels, extra, sizeof(pixels));
                break;
            }
            if (!draw)
                continue;
            if (destRgba != nullptr) {      /* the 32-bit output: each index as its colour */
                for (uint32_t row = 0; row < 4; row++) {
                    uint32_t *to = destRgba + (ptrdiff_t)(by + row) * pitch + bx;

                    for (int i = 0; i < 4; i++)
                        to[i] = table[pixels[row * 4 + i]];
                }
                continue;
            }
            for (uint32_t row = 0; row < 4; row++)
                memcpy(dest + (ptrdiff_t)(by + row) * pitch + bx, pixels + row * 4, 4);
        }
    }
}

void SmackerDecoder::DecodeFrame(uint32_t frame, uint8_t *dest, int pitch)
{
    ApplyPalette(frame);
    DecodeVideo(frame, dest, pitch);
}

/* ---- the SMACKW32 calls ---- */

SmackPlayer::SmackPlayer()
    : m_frameNum(0), m_buffer(nullptr), m_bufferRgba(nullptr), m_colours(nullptr), m_pitch(0), m_rects(0), m_waited(0),
      m_due(0xffffffffu), m_period(0)
{
}

/*
 * SMACKW32 SmackOpen: the header read; the frame time from the header's rate (in 1/100 ms: a positive rate is
 * milliseconds, times 100; a negative one is already in 1/100 ms; 0 gives no wait at all); the first frame made
 * ready. 1.2's SMACKW32 opens only "SMK2" files; SMK4 files are opened as well (the decoder knows both).
 */
SmackPlayer *SmackPlayer::Open(const uint8_t *data, size_t size)
{
    SmackPlayer *player = new SmackPlayer();

    if (!player->m_decoder.OpenMemory(data, size)) {
        delete player;
        return nullptr;
    }
    player->m_period = player->m_decoder.FrameRate() < 0 ? (uint32_t)-player->m_decoder.FrameRate()
                                                          : (uint32_t)player->m_decoder.FrameRate() * 100;
    player->Prepare();
    return player;
}

/* SMACKW32 SmackClose: the file and the player freed */
void SmackPlayer::Close()
{
    delete this;
}

/* SMACKW32 SmackToBuffer: where the frames go (pitch bytes a row, (left, top) the first pixel) */
void SmackPlayer::ToBuffer(int left, int top, int pitch, int destHeight, uint8_t *buffer)
{
    (void)destHeight;   /* only for upside-down buffers */
    m_bufferRgba = nullptr;
    m_colours = nullptr;
    if (buffer == nullptr) {
        m_buffer = nullptr;
        return;
    }
    m_buffer = buffer + (ptrdiff_t)top * pitch + left;
    m_pitch = pitch;
}

/* the port's: SmackToBuffer into a 32-bit buffer (pitch pixels a row), each index written as colours[index] */
void SmackPlayer::ToBuffer(int left, int top, int pitch, int destHeight, uint32_t *buffer, const uint32_t *colours)
{
    (void)destHeight;
    m_buffer = nullptr;
    if (buffer == nullptr || colours == nullptr) {
        m_bufferRgba = nullptr;
        m_colours = nullptr;
        return;
    }
    m_bufferRgba = buffer + (ptrdiff_t)top * pitch + left;
    m_colours = colours;
    m_pitch = pitch;
}

/*
 * SMACKW32 SmackWait (without a sound track): once the current frame has been let go, 0 until the next frame. The
 * first call starts the clock (the frame is due one frame time later). When the due time has come it moves on by
 * one frame time (or to a frame time from now when more than a frame late), and the frame is let go.
 */
int SmackPlayer::Wait(uint32_t nowMs)
{
    uint32_t now;

    if (m_waited)
        return 0;
    now = nowMs * 100;
    if (m_due == 0xffffffffu) {
        m_due = now + m_period;
        return 1;
    }
    if (m_due <= now) {
        uint32_t late;

        m_due += m_period;
        late = now - m_due;
        if (m_period < late)
            m_due = now + m_period;
        if (m_period != 0)
            m_waited = 1;
        return 0;
    }
    return 1;
}

/* SMACKW32 SmackDoFrame: the current frame's video decoded into the buffer (its palette was applied when it became
   the current frame); the frame's rectangle is then waiting for SmackToBufferRect */
void SmackPlayer::DoFrame()
{
    if (m_bufferRgba != nullptr)
        m_decoder.DecodeVideoRgba(m_frameNum, m_bufferRgba, m_pitch, m_colours);
    else if (m_buffer != nullptr)
        m_decoder.DecodeVideo(m_frameNum, m_buffer, m_pitch);
    else
        return;
    m_rects = 1;
}

/* SMACKW32 SmackToBufferRect: 1 the first time after SmackDoFrame (the frame's rectangle), then 0 */
int SmackPlayer::ToBufferRect()
{
    if (!m_rects)
        return 0;
    m_rects = 0;
    return 1;
}

/* SMACKW32 SmackNextFrame: the next frame made ready */
void SmackPlayer::NextFrame()
{
    m_frameNum++;
    Prepare();
}

/* SMACKW32 SmackGoto: frame n (SMACKW32 goes to n - 1 for n > 0), when not already there: sought and made ready */
void SmackPlayer::Goto(uint32_t frame)
{
    if (frame != 0)
        frame--;
    if (frame != m_frameNum) {
        m_frameNum = frame;
        Seek();
        Prepare();
    }
}

/* SMACKW32's seek: at frame 0 the palette is set back to black (the frames before n are not decoded again) */
void SmackPlayer::Seek()
{
    if (m_frameNum == 0)
        m_decoder.ResetPalette();
}

/*
 * SMACKW32's frame start: the "let go" flag cleared; past the last frame back to the first (or, with a ring frame,
 * to the ring frame, then on to frame 1); the frame's palette changes applied.
 */
void SmackPlayer::Prepare()
{
    m_waited = 0;
    if (m_frameNum >= m_decoder.Frames()) {
        if (!(m_decoder.Flags() & 1)) {
            m_frameNum = 0;
            Seek();
        } else if (m_frameNum != m_decoder.Frames()) {
            m_frameNum = 1;
        }
    }
    m_decoder.ApplyPalette(m_frameNum);
}
