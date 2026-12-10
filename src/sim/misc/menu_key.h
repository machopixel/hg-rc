/*
 * Functions at 0x10035478..0x1003ce98 (driver-table calls, plugin probe, sound state set-up and a few state
 * switches).
 */
#ifndef HG_SIM_UNSORTED_1003_W6E_H
#define HG_SIM_UNSORTED_1003_W6E_H

#include <stdint.h>
#include "../util/access.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

#ifndef HG_SIM_W6E_FLOAT_ACCESS
#define HG_SIM_W6E_FLOAT_ACCESS
/* A float of the original's data at a byte offset (may alias anything, like the U32 family in util/access.h). */
typedef float HG_MAY_ALIAS w6e_f32;
static inline uint32_t W6e_Bits(float f)
{
    union {
        float f;
        uint32_t u;
    } v;
    v.f = f;
    return v.u;
}
static inline float W6e_Float(uint32_t u)
{
    union {
        float f;
        uint32_t u;
    } v;
    v.u = u;
    return v.f;
}
#endif

#endif
