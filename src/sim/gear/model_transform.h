#ifndef HG_SIM_GEAR_MODEL_TRANSFORM_H
#define HG_SIM_GEAR_MODEL_TRANSFORM_H
#include <stdint.h>
#include "../view/mat3x4_invert.h"

/* Transforms the three floats at p by the matrix of record [0x101507f8] of the 0x7c-byte table at 0x101a11c8, unless that index is -1. */
void __cdecl Model_TransformPoint(float *p);

#endif
