#ifndef HG_SIM_RENDER_GFX_DRAW_H
#define HG_SIM_RENDER_GFX_DRAW_H
#include <stdint.h>
#include "../view/screen_types.h"
#include "../hud/gfx_draw.h"

/*
 * The library's entry points: each runs the routine above and, with the
 * full-resolution HUD on (src/hooks/hooks_hud.c sets g_w30HudApi / g_w30Scratch / g_w30Cells), draws a pane of the
 * renderer's HUD buffer into scratch memory and hands the same drawing to the renderer.
 */
int32_t __cdecl W30_Line(ScreenRect *pane, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t mode, uint32_t color);

int32_t __cdecl W30_Shape(ScreenRect *pane, const uint8_t *table, int32_t number, int32_t x, int32_t y);

int32_t __cdecl W30_Wipe(ScreenRect *pane, uint32_t color);

int32_t __cdecl W30_Char(ScreenRect *pane, int32_t x, int32_t y, const uint8_t *font, int32_t code,
                         const uint8_t *lookaside);

#endif
