#ifndef HG_SIM_UTIL_MAT3_ORTHONORMALISE_H
#define HG_SIM_UTIL_MAT3_ORTHONORMALISE_H
#include <stdint.h>
#include "../weapon/gear_explode.h"
#include "access.h"

/* Runs 0x10068bb2 (angle a), 0x10068c48 (b) and 0x10068ce0 (c) on the point and stores it; nothing when an output is 0. */
void __cdecl Vec_RotateXYZ(float x, float y, float z, float a, float b, float c, uint32_t *outX, uint32_t *outY,
                          uint32_t *outZ);

#endif
