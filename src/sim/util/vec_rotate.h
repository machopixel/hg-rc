#ifndef HG_SIM_UTIL_VEC_ROTATE_H
#define HG_SIM_UTIL_VEC_ROTATE_H
#include <stdint.h>
#include "../gear/vec_rotate.h"
#include "../libm/hg_math.h"

/* Takes a float, returns a double in st(0) (the sine of an angle in the units used here, see Vec_RotateXY). */

/*
 * Rotates the point (x, y) by `angle`: with s = 0x10084766(angle) and c = 0x10084766(angle + 90.0f) it stores
 * x * c - y * s in *outA and x * s + y * c in *outB, and `raw` unchanged in *outC. Does nothing when one of the three
 * pointers is NULL or fabs(angle) is below 1e-7f (g_rangeTiny), or NaN.
 */
void __cdecl Vec_RotateXY(float x, float y, uint32_t raw, float angle, float *outA, float *outB, uint32_t *outC);

#endif
