/*
 * Functions of HGSIM.DLL in 0x1008xxxx. A "rect" is five dwords as in view/view.h (x0, y0, x1, y1 at +4, +8, +0xc,
 * +0x10), 16.16 fixed point.
 */
#ifndef HG_SIM_UNSORTED_1008_W3T_H
#define HG_SIM_UNSORTED_1008_W3T_H

#include <stdint.h>
#include "../view/screen_types.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * 1 when the point (x, y) is within a circle in the middle of rect: the
 * distance is x - half the width, and y - half the height divided by the float
 * at +0x44 of the camera (pointer at 0x1014cae0) truncated; the squared distance
 * is compared with the square of (width / 2 - 1), the width being x1 - x0 + 1.
 */
int __cdecl Pane_InCircle(const ScreenRect *rect, int x, int y);

#endif
