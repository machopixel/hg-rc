#ifndef HG_SIM_UTIL_MATH_CLAMP_2_H
#define HG_SIM_UTIL_MATH_CLAMP_2_H
#include <stdint.h>

/*
 * Returns lo when value < lo (or either is NaN), hi when value > hi, else value. The original returns it in st(0), as a float.
 */
float __cdecl Math_ClampFloat_100686ea(float value, float lo, float hi);

#endif
