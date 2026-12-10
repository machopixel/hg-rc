/*
 * Functions at 0x1008xxxx: the scene-cell lists (moving objects between the cells of the 9 x 9 grid at g_world.cells
 * and freeing them), the screen size of a display driver, small rectangle helpers and the camera override that
 * 0x1008fb20 installs and 0x1008fd5a takes back.
 */
#ifndef HG_SIM_UNSORTED_1008_W6F_H
#define HG_SIM_UNSORTED_1008_W6F_H

#include <stdint.h>
#include "../view/screen_types.h"
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library's sqrt (a double on the stack, the result in st(0)) and _strcmpi. */
#define W6F_SQRT hg_sqrt

/*
 * The point on the border of a rectangle of half size ((+0xc - +4 + 1) >> 1, (+0x10 - +8 + 1) >> 1) in the
 * direction of `pt` (see Pane_FitRatio), written to out. Returns out.
 */
int32_t *__cdecl Pane_BorderPoint(const ScreenRect *rect, const int32_t *pt, int32_t *out);

#endif
