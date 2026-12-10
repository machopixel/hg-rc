#ifndef HG_SIM_UTIL_VEC_LENGTH_2_H
#define HG_SIM_UTIL_VEC_LENGTH_2_H
#include <stdint.h>
#include "../view/screen_types.h"
#include "../hud/camera_pop.h"
#include "../libm/hg_math.h"

/*
 * sqrt(x * x + y * y + z * z) in doubles. Like Math_Hypot the original returns the double in st(0) (the
 * float copy it stores in a local is never read), so this returns the double.
 */
double __cdecl Vec_LengthDouble(float x, float y, float z);

/*
 * Scales `rect` around its centre (Rect_ScaleAroundCenter) into `out` by the size of entry `index` of the
 * table `table` (Gfx_ShapeHeader: width in the high word, height in the low word) divided by the rectangle's
 * size, as 16.16 factors. Returns out.
 */
ScreenRect *__cdecl Rect_ScaleByEntry(const ScreenRect *rect, ScreenRect *out, void *table, int32_t index);

#endif
