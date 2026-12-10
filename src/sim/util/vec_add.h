#ifndef HG_SIM_UTIL_VEC_ADD_H
#define HG_SIM_UTIL_VEC_ADD_H
#include <stdint.h>
#include "../ai/vec_add.h"

/* If the three output pointers are all non-NULL: *outX = ax + bx, *outY = ay + by, *outZ = az + bz (floats). */
void __cdecl Vec_Add(float ax, float ay, float az, float bx, float by, float bz, float *outX, float *outY, float *outZ);

#endif
