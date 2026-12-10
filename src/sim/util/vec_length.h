#ifndef HG_SIM_UTIL_VEC_LENGTH_H
#define HG_SIM_UTIL_VEC_LENGTH_H
#include <stdint.h>
#include "../fx/vec_length.h"

/*
 * Estimate of the length of the vector (x, y, z): with the absolute values
 * sorted so that a is the largest of |x|, |z| and then of |y| (the other two
 * are not sorted against each other), the result is (a * K + b + c) / K, K the
 * float at g_mathFour. The original leaves it in st(0) (unrounded), so it is
 * returned as a double; callers that store it to a float round it themselves.
 */
double __cdecl Vec_Length(float x, float y, float z);

/* Divides the three floats by their Vec_Length length when that is greater than the float at g_mathTiny. */
void __cdecl Vec_NormaliseTable(float *x, float *y, float *z);

#endif
