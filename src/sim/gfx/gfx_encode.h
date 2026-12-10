#ifndef HG_SIM_GFX_GFX_ENCODE_H
#define HG_SIM_GFX_GFX_ENCODE_H
#include <stdint.h>
#include "../hud/gfx_draw_2.h"

/* ---- gfx/gfx_encode.c: the shape encoder ---- */
/*
 * Shape encoder packet (mode, back, xpos), state in the DLL's globals 0x1015365d..0x10153691: 0 starts a row, 1 puts
 * out different cells, 2 a run of equal ones, 3 keeps transparent ones pending, 4 ends the row; the cells are the
 * source up to [0x10153669] less `back`. The original keeps EAX and ECX for its caller.
 */
void __cdecl Gfx_EncodePacket(int32_t mode, int32_t back, int32_t xpos);

/* One row of `count` cells from [0x10153665] into packets (`key` transparent). */
void __cdecl Gfx_EncodeRow(uint32_t count, uint32_t key, int32_t xpos);

struct ScreenRect;
/*
 * Encodes the pane's cells that are not `key` into a run-length shape at `out` (0: only measures): header {pane size,
 * x << 16 | y, bounding box}, then the rows of the box. Returns the size in bytes (-1 / -2 as the character draw).
 */
int32_t __cdecl Gfx_EncodeShape(const struct ScreenRect *pane, uint32_t key, int32_t x, int32_t y, uint8_t *out);

#endif
