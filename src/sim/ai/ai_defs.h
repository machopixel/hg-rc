/*
 * Float access at a byte offset, next to the integer
 * accessors of access.h, and the bit pattern of a float.
 */
#ifndef HG_SIM_UTIL_W3T_H
#define HG_SIM_UTIL_W3T_H

#include <stdint.h>

#include "../util/access.h"

typedef float HG_MAY_ALIAS f32a;

#define FL32(p, off) (*(f32a *)(BYTES(p) + (off)))

static inline float BitsToFloat(uint32_t bits)
{
    union {
        uint32_t u;
        float f;
    } v;

    v.u = bits;
    return v.f;
}

#endif
