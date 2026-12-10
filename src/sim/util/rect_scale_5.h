#ifndef HG_SIM_UTIL_RECT_SCALE_5_H
#define HG_SIM_UTIL_RECT_SCALE_5_H
#include <stdint.h>
#include "../view/screen_types.h"
#include "../view/view.h"

/* out.x = point.x * width of area, out.y = point.y * height of area. Returns out. */
ScreenPoint *__cdecl Rect_ScalePoint(const ScreenRect *area, const ScreenPoint *point, ScreenPoint *out);

/* out = rect scaled to the size of area and moved to its origin. Returns out. */
ScreenRect *__cdecl Rect_ScaleToRect(const ScreenRect *area, const ScreenRect *rect, ScreenRect *out);

/* out = a + (b - a) * t on the x pair (skipped if skip == 2) and the y pair (skipped if skip == 1). Returns out. */
ScreenRect *__cdecl Rect_Interpolate(const ScreenRect *a, const ScreenRect *b, ScreenRect *out, int32_t t, int32_t skip);

#endif
