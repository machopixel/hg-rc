#ifndef HG_SIM_UTIL_VEC_NORMALISE_2_H
#define HG_SIM_UTIL_VEC_NORMALISE_2_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../world/cell_for.h"

/*
 * Normalises the vector (*x, *y, *z) with the C library sqrt when its length is above the float [g_mathTiny]
 * (each component divided by the length rounded to float).
 */
void __cdecl Vec_Normalise(float *x, float *y, float *z);

#endif
