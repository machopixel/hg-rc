#ifndef HG_SIM_RENDER_RENDER_DRAW_4_H
#define HG_SIM_RENDER_RENDER_DRAW_4_H
#include <stdint.h>
#include "../world/node_set_3.h"

/*
 * Five vertices (x, y) = the ten integer arguments as floats, each with dword +0x10 = colour and +0x18 = 0xff000000
 * (the other fields are not set, as in the original), drawn through the function in dword 0x1014cb4c with
 * (5, vertices, colour). Returns what that function returns.
 */
uint32_t __cdecl Render_DrawGroundQuad(int x0, int y0, int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4,
                              uint32_t colour);

#endif
