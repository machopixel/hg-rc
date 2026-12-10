#ifndef HG_SIM_GEAR_ANIM_FRAME_2_H
#define HG_SIM_GEAR_ANIM_FRAME_2_H
#include <stdint.h>
#include "../world/camera_load.h"

/*
 * pair holds two pointers: a state block N and an animation block O.
 * Only when N+0 is 1 does it work: out = O+0xc is the rect it writes (also the
 * return value, 0 otherwise). With flip 0 the rects at O+4 / O+8 are the start
 * and end, with flip non-zero they are swapped. When N+4 is 0 the start rect is
 * copied and N+8 reset; otherwise N+8 grows by the dword at 0x1015dc80 and
 * t = (N+8 << 16) / O+0, signed, truncated toward zero. For t >= 0x10000 the end
 * rect is copied, N+8 reset and N+0 becomes 0, else out = Rect_Interpolate(start, end, t).
 * Always ends with N+4 = old N+0 and N+0 = the new state. The original raises a
 * divide error for O+0 == 0 or a quotient outside 32 bits; this version does not.
 */
struct AnimPair;
ScreenRect *__cdecl Anim_FrameRect(int flip, const struct AnimPair *pair);

#endif
