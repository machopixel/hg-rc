#ifndef HG_SIM_UTIL_POINT_TO_H
#define HG_SIM_UTIL_POINT_TO_H
#include <stdint.h>
#include "../world/cell_insert.h"

/* out[0] = (in[0] << 16) / 319 and out[1] = (in[1] << 16) / 199, signed, truncated toward zero. Returns out. The original raises a divide error when a quotient does not fit 32 bits; this version wraps. */
int32_t *__cdecl Point_ToFraction(const int32_t *in, int32_t *out);

#endif
