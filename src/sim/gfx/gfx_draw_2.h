#ifndef HG_SIM_GFX_GFX_DRAW_2_H
#define HG_SIM_GFX_GFX_DRAW_2_H
#include <stdint.h>
#include "../view/screen_types.h"
#include "../hud/gfx_draw_2.h"

/* ---- gfx/gfx_draw_2.c: lines ---- */
/*
 * Line draw (pane, x0, y0, x1, y1, mode, colour): pane-relative ends cut to the pane by outcodes with 0.32 fixed-point
 * rounding (as the 16-bit routine 0x100ef727), cells by x- / y-major, diagonal or straight stepping; mode 0 sets the
 * colour byte, mode 1 maps each cell through the 256-byte table `colour` points to; modes above 1 (a callback, no
 * caller) draw nothing. Returns 2 for a line wholly outside, else 1 when it was cut, 0 when not (straight lines: 0,
 * the original an unset flag). -1 / -2 as the character draw.
 */
int32_t __cdecl Gfx_DrawLine(const ScreenRect *pane, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t mode,
                             uint32_t color);

/*
 * Ellipse outline / filled ellipse (pane, x, y, rx, ry, colour): midpoint stepping about pane-relative (x, y), each
 * cell (outline) or row (filled) cut to the pane; a radius of 0 draws the line (x - rx, y - ry) .. (x + rx, y + ry)
 * and returns its result. -1 / -2 as the character draw, else the original's last EAX.
 */
int32_t __cdecl Gfx_DrawEllipse(const ScreenRect *pane, int32_t x, int32_t y, int32_t rx, int32_t ry, uint32_t colour);

#endif
