#ifndef HG_SIM_UTIL_MATH_CLAMP_H
#define HG_SIM_UTIL_MATH_CLAMP_H
#include <stdint.h>

/* x limited to [-limit, limit] (x when it is NaN; limit is returned when x > limit, -limit when -limit > x). The original returns it in st(0). */
float __cdecl Math_ClampSymmetric_100c351c(float x, float limit);

#endif
