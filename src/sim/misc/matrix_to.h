#ifndef HG_SIM_MISC_MATRIX_TO_H
#define HG_SIM_MISC_MATRIX_TO_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../world/matrix_to.h"

void __cdecl Quat_ToMatrix(const float *q, float *m);

void __cdecl Matrix_ToQuat(float *m, float *q);

#endif
