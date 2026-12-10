#ifndef HG_SIM_UTIL_ANGLE_WRAP_H
#define HG_SIM_UTIL_ANGLE_WRAP_H
#include <stdint.h>
#include "../gfx/lzw_alloc.h"
#include "../libm/hg_math.h"

/*
 * Wraps x into the range of the period p = obj[0x10] (float): r = fmod(x, p) (as a double); when r is more than p / 2
 * the result is (float)r - p, when -(p / 2) is more than (float)r it is (float)r + p, else (float)r. The result is
 * stored in the float obj[4] and returned (in st(0), as float).
 */
float __cdecl Angle_WrapPeriod(void *obj, float x);

#endif
