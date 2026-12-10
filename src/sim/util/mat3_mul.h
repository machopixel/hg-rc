#ifndef HG_SIM_UTIL_MAT3_MUL_H
#define HG_SIM_UTIL_MAT3_MUL_H
#include <stdint.h>
#include "../render/mat3_mul.h"

/*
 * Multiplies the vector (*a, *b, *c) by the 3x3 matrix of nine floats at m (rows of three:
 * *a = m0 * x + m1 * y + m2 * z, *b = m3 * x + .., *c = m6 * x + ..) and stores the result back
 * through the three pointers (the products are summed in double and rounded to float on the store).
 */
void __cdecl Mat3_MulVec(const float *m, float *a, float *b, float *c);

#endif
