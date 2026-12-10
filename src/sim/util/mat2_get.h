#ifndef HG_SIM_UTIL_MAT2_GET_H
#define HG_SIM_UTIL_MAT2_GET_H
#include <stdint.h>
#include "../hud/mat2_get.h"

/* The float at index row * 2 + column of the array p, or 0.0 when p is null. Returned in st(0). */
float __cdecl Mat2_Get(const float *p, int row, int column);

#endif
