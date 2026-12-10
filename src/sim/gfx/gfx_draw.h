#ifndef HG_SIM_GFX_GFX_DRAW_H
#define HG_SIM_GFX_GFX_DRAW_H
#include <stdint.h>
#include "../view/screen_types.h"
#include "../hud/gfx_draw_2.h"

/* Pixel set (pane, x, y, colour) at pane-relative (x, y): the old byte; -1 / -2 as the character draw, -3 outside
   the pane. */
int32_t __cdecl Gfx_SetPixel(const ScreenRect *pane, int32_t x, int32_t y, uint32_t colour);

/* Pixel read (pane, x, y): the byte; -1 / -2 / -3 as the pixel set. */
int32_t __cdecl Gfx_GetPixel(const ScreenRect *pane, int32_t x, int32_t y);

/* Pane fill (pane, colour): the pane cut to its window; 0 (-1 / -2 as the character draw). */
int32_t __cdecl Gfx_FillPane(const ScreenRect *pane, uint32_t colour);

/*
 * Shape draw without clipping (pane, shape, x, y, slot): the shape's run-length rows (bounds at +8..+0x14, rows
 * from +0x18) at pane-relative (x, y). The original keeps the window's pitch in the fifth argument's stack slot.
 * Returns 0.
 */
int32_t __cdecl Gfx_DrawShapeNoClip(const ScreenRect *pane, const uint8_t *shape, int32_t x, int32_t y, int32_t slot);

/*
 * Shape draw (pane, shape table, number, x, y): shape number of the table (offset at +8 + 8 * number) cut to the
 * pane: -4 for empty bounds, -3 wholly outside, the unclipped routine when wholly inside, else rows above the pane
 * skipped and each row cut on the left and / or right. -1 / -2 as the character draw, else 0.
 */
int32_t __cdecl Gfx_DrawShape(const ScreenRect *pane, const uint8_t *table, int32_t number, int32_t x, int32_t y);

/* The two above with every colour through the 256-byte remap table 0x10154eac. */
int32_t __cdecl Gfx_DrawShapeRemap(const ScreenRect *pane, const uint8_t *shape, int32_t x, int32_t y, int32_t slot);

int32_t __cdecl Gfx_DrawShapeRemapB(const ScreenRect *pane, const uint8_t *table, int32_t number, int32_t x, int32_t y);

#endif
