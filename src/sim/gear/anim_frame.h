#ifndef HG_SIM_GEAR_ANIM_FRAME_H
#define HG_SIM_GEAR_ANIM_FRAME_H
#include <stdint.h>
#include "../world/cell_insert.h"

/*
 * Same animation as Anim_FrameRect, in two phases: pair holds a state block N and an animation block O.
 * Only when N+0 is 1 does it work: out = O+0xc is the rect it writes (also the return value, 0 otherwise).
 * With flip 0 A = O+4 and B = O+8, otherwise they are swapped. When N+4 is 0, out = A and N+8 = 0. Otherwise
 * N+8 grows by the dword 0x1015dc80 and t = (N+8 << 16) / O+0. For t >= 0x10000 out = B, N+8 = 0 and N+0
 * becomes 0. For t <= 0x8000 out = A and Rect_Interpolate(A, B, out, 2t, 1) moves the x pair; above that
 * out = B and Rect_Interpolate(A, B, out, 2(t - 0x8000), 2) moves the y pair. Ends with N+4 = old N+0 and
 * N+0 = the new state. The original raises a divide error for O+0 == 0 or a quotient outside 32 bits; this
 * version does not.
 */
struct AnimPair;
ScreenRect *__cdecl Anim_FrameRectAlt(int flip, const struct AnimPair *pair);

#endif
