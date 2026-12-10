/* The GIF decoder's state record (the caller's, 0x502e bytes; Gif_Decode). Packed to 2:
   the record ends on a word boundary. Fields read both ways are HgWords. */
#ifndef HG_SIM_DATA_GIFSTATE_H
#define HG_SIM_DATA_GIFSTATE_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

#define GIF_CODES 0x1000

#pragma pack(push, 2)
typedef struct GifState {
    uint32_t next;              /* +0x0: the next free code */
    uint32_t limit;             /* +0x4: the code count at which the code size grows */
    uint32_t linePos;           /* +0x8: the pixels in the line buffer */
    HgWord row;                 /* +0xc: the current row */
    uint32_t blockLeft;         /* +0x10: the bytes left in the data sub-block */
    uint32_t bits;              /* +0x14: the bit buffer */
    HgWord bitCount;            /* +0x18 */
    HgWord codeSize;            /* +0x1c */
    uint32_t rowLeft;           /* +0x20: the pixels left in the row */
    uint32_t width;             /* +0x24 */
    HgWord height;              /* +0x28 */
    uint8_t interlaced;         /* +0x2c: 0x40 */
    uint8_t pass;               /* +0x2d: the interlace pass */
    uint8_t string[GIF_CODES];  /* +0x2e: a code's string, last byte first */
    uint8_t first[GIF_CODES];   /* +0x102e: each code's first byte */
    uint8_t last[GIF_CODES];    /* +0x202e: its last byte */
    uint16_t prefix[GIF_CODES]; /* +0x302e: its prefix code (0xffff none, 0xfffe unused) */
} GifState;
#pragma pack(pop)

#define GS_AT(member, off) typedef char GifState_##member##_At[offsetof(GifState, member) == (off) ? 1 : -1]
GS_AT(height, 0x28);
GS_AT(interlaced, 0x2c);
GS_AT(string, 0x2e);
GS_AT(first, 0x102e);
GS_AT(last, 0x202e);
GS_AT(prefix, 0x302e);
#undef GS_AT
typedef char GifState_Size[sizeof(GifState) == 0x502e ? 1 : -1];

#endif
