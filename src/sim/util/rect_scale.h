#ifndef HG_SIM_UTIL_RECT_SCALE_H
#define HG_SIM_UTIL_RECT_SCALE_H
#include <stdint.h>
#include "../view/screen_types.h"
#include "../menu/rect_scale.h"

/*
 * rect: five dwords as in view.h (x0, y0, x1, y1 at +4, +8, +0xc, +0x10). out =
 * the rect scaled by sx (x) and sy (y), 16.16 fixed point rounded, about its
 * middle point ((x1 - x0 + 1) >> 1 + x0, same for y), which stays in place.
 * Returns out.
 */
ScreenRect *__cdecl Rect_ScaleAroundCenter(const ScreenRect *rect, ScreenRect *out, int32_t sx, int32_t sy);

#endif
