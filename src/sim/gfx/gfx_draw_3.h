#ifndef HG_SIM_GFX_GFX_DRAW_3_H
#define HG_SIM_GFX_GFX_DRAW_3_H
#include <stdint.h>
#include "../view/screen_types.h"
#include "../hud/gfx_draw_2.h"

/* ---- gfx/gfx_draw_3.c: the rotated / scaled shape draw ---- */
/*
 * Shape `number` of the table at pane-relative (x, y), turned by `angle` (tenths of a degree) and scaled by the
 * 16.16 factors sx / sy about its origin; flags bit 0 draws through the remap table 0x10154eac, bit 1 keeps the
 * scratch image as it is (else the shape is drawn upright into it first, 0xff transparent). Without a turn or
 * scale: the shape draw 0x100e91dc / 0x100e96c6 and its result. Else the quad is filled from the image (vertex table
 * 0x10154fac, step table 0x10154ffc); returns -1 / -2 as the character draw, else the original's last EAX.
 */
void __cdecl Gfx_DrawShapeRotated(const ScreenRect *pane, const uint8_t *table, int32_t number, int32_t x, int32_t y,
                             uint8_t *image, int32_t angle, int32_t sx, int32_t sy, uint32_t flags);

#endif
