/*
 * Functions at 0x1008xxxx: the grid cell of a scene object and the frame of a bitmap. Floating point is computed in
 * double and truncated with Render_Ftol (bit-exact, see world/bits_of.h).
 */
#ifndef HG_SIM_UNSORTED_1008_W7O_H
#define HG_SIM_UNSORTED_1008_W7O_H

#include <stdint.h>
#include "../view/screen_types.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * With w = bmp[3] - bmp[1] and h = bmp[4] - bmp[2] (dwords): the four sides (0,0)-(w,0), (w,0)-(w,h),
 * (w,h)-(0,h), (0,h)-(0,0) through 0x100ef727 with the 16-bit colour word [0x101659e0 + 2 * colour].
 */
void __cdecl Pane_DrawFrame(ScreenRect *bmp, int32_t colour);

#endif
