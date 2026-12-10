/* The graphics library's state, named. */
#ifndef HG_SIM_DATA_GFXDATA_H
#define HG_SIM_DATA_GFXDATA_H

#include <stdint.h>

/* the shape encoder's state (was 0x1015365d..0x10153694) */
#pragma pack(push, 1)
typedef struct GfxEncoder {
    uint8_t *out;               /* the output (0: only measure) */
    int32_t skip;               /* the pending transparent count */
    const uint8_t *row;         /* the current row's start */
    const uint8_t *end;         /* the source position after the current packet */
    uint8_t *dst;               /* the output position (from the header's size when only measuring) */
    const uint8_t *src;         /* the source position */
    uint8_t unused18[0x10];
    int32_t x0, y0, x1, y1;     /* the bounding box */
} GfxEncoder;
#pragma pack(pop)
#if UINTPTR_MAX == 0xffffffffu
typedef char GfxEncoderSize[sizeof(GfxEncoder) == 0x38 ? 1 : -1];
#endif
extern GfxEncoder g_gfxEncoder;

/* the start of each source / destination row of the remap copy (Gfx_SetRemap's caller) (were 0x10153695, 0x10154295) */

/* the GIF reader: the code masks by bit count, the interlace passes' row steps and first rows, the pane it draws to
   (were 0x10154e95, 0x10154e9e, 0x10154ea3, 0x10154ea8) */

/* the colour remap table of the shape drawer (Gfx_SetRemap sets it) (was 0x10154eac) */
extern uint8_t g_gfxRemap[0x100];

/* the rotated shape's four corners: x, y, -, u, v (was 0x10154fac) */
extern int32_t g_gfxCorners[4][5];

#endif
