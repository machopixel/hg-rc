#ifndef HG_SIM_UTIL_MATH_INSIDE_H
#define HG_SIM_UTIL_MATH_INSIDE_H
#include <stdint.h>

/*
 * 1 when -b < a < b and -d < c < d, else 0 (floats). Each comparison is the x87 one that is also true when a NaN is
 * involved, so a NaN counts as inside.
 */
int __cdecl Math_InsideBox2D(float a, float b, float c, float d);

#endif
