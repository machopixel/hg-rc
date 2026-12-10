#ifndef HG_SIM_UTIL_VEC_ROTATE_2_H
#define HG_SIM_UTIL_VEC_ROTATE_2_H
#include <stdint.h>
#include "../gear/gear_eject.h"
#include "../libm/hg_math.h"

/*
 * The same rotation for the (y, z) part of a vector, in floats: nothing at all unless outA, outB and outC are not NULL and
 * |angle| is at least [g_rangeTiny] (fabs through 0x100fcb70). *outA = x (the 32 bits, unchanged), *outB = y * c - z * s,
 * *outC = y * s + z * c with s = 0x10084766(angle) and c = 0x10084766(angle + [0x1012b650]) as floats.
 */
void __cdecl Vec_RotateYZ(uint32_t x, float y, float z, float angle, uint32_t *outA, float *outB, float *outC);

#endif
