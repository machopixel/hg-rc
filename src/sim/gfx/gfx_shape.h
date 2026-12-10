#ifndef HG_SIM_GFX_GFX_SHAPE_H
#define HG_SIM_GFX_GFX_SHAPE_H
#include <stdint.h>
#include "../hud/gfx_draw_2.h"

/* ---- record fields, the colour table 0x10156dcc, GIF headers ---- */
/* A font's height (font +8). */
int32_t __cdecl Gfx_FontHeight(const uint8_t *font);

/* A shape table's shape count (table +4). */
int32_t __cdecl Gfx_ShapeCount(const uint8_t *table);

/* A glyph's width: the first dword of glyph `code` (font +0x10 + 4 * code holds its offset from the font). */
int32_t __cdecl Gfx_GlyphWidth(const uint8_t *font, int32_t code);

/* The first dword of shape `number` (table +8 + 8 * number holds its offset from the table). */
uint32_t __cdecl Gfx_ShapeHeader(const uint8_t *table, int32_t number);

/* Shape `number`'s origin: x (+8) << 16 | y (+0xc) & 0xffff. Two identical copies in the DLL. */
uint32_t __cdecl Gfx_ShapeOrigin(const uint8_t *table, int32_t number);

uint32_t __cdecl Gfx_ShapeOriginB(const uint8_t *table, int32_t number);

/* Shape `number`'s size: (x1 - x0 + 1) << 16 | (y1 - y0 + 1) & 0xffff (bounds at +8..+0x14). Two copies. */
uint32_t __cdecl Gfx_ShapeSize(const uint8_t *table, int32_t number);

uint32_t __cdecl Gfx_ShapeSizeB(const uint8_t *table, int32_t number);

/* Shape `number`'s palette (its dword at +0xc: offset of {count, then count x {index, r, g, b}}) into the 3-byte
 * palette `rgb`; nothing without one. A count of 0 runs 2^32 times, as in the original. */
void __cdecl Gfx_ShapePalette(const uint8_t *table, int32_t number, uint8_t *rgb);

/* The colour table 0x10156dcc: entry `index` (the result keeps the index's top 16 bits, as the original's ax). */
uint32_t __cdecl Gfx_GetColour(int32_t index);

/* Sets entry `index` to the low 16 bits of `colour`; returns the index (the original's eax). */
int32_t __cdecl Gfx_SetColour(int32_t index, uint32_t colour);

/* The whole table (0x200 bytes) from `table`. */
void __cdecl Gfx_SetColourTable(const uint32_t *table);

#endif
