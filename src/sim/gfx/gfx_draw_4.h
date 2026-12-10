#ifndef HG_SIM_GFX_GFX_DRAW_4_H
#define HG_SIM_GFX_GFX_DRAW_4_H
#include <stdint.h>
#include "../view/screen_types.h"
#include "../hud/gfx_draw_2.h"

/* ---- 8-bit text ---- */
/*
 * Character draw (pane, x, y, font, code, lookaside): the glyph (font +0x10 + 4 * code: width, then width x height
 * bytes; height at font +8) at pane-relative (x, y), cut to the pane and its window {buffer, pitch - 1, height - 1};
 * without a lookaside the bytes are copied, with one each byte goes through it (0xff transparent). Returns the
 * glyph's width (-1 for an empty window, -2 for an empty pane).
 */
int32_t __cdecl Gfx_DrawChar(const ScreenRect *pane, int32_t x, int32_t y, const uint8_t *font, int32_t code,
                             const uint8_t *lookaside);

/* String draw: the characters one after another (the first even for an empty text); the last one's result. */
int32_t __cdecl Gfx_DrawString(const ScreenRect *pane, int32_t x, int32_t y, const uint8_t *font, const uint8_t *text,
                             const uint8_t *lookaside);

#endif
