#ifndef HG_SIM_UTIL_MAT_FROM_H
#define HG_SIM_UTIL_MAT_FROM_H
#include <stdint.h>
#include "../world/hud_shake.h"

/*
 * Passes its seven arguments, in the same order, to Mat3_FromAngles with 0 as an eighth. The arguments after the first
 * are floats and are passed through bit for bit.
 */
void __cdecl Mat_FromAngles(float *a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);

#endif
