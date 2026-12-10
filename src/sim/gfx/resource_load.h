/*
 * Functions at 0x10040191..0x1004ee50: the GIF file writer (header, LZW image data), loaders of small resource
 * records, a network packet handler and a few float helpers.
 */
#ifndef HG_SIM_UNSORTED_1004_W7M_H
#define HG_SIM_UNSORTED_1004_W7M_H

#include <stdint.h>
#include "../data/gif.h"
#include "../util/access.h"
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

/* The C library fmod (x, y) on doubles; result in st(0). */
#define W7M_FMOD hg_fmod

#ifndef HG_SIM_W7M_FLOAT_ACCESS
#define HG_SIM_W7M_FLOAT_ACCESS
/* A float of the original's data at a byte offset (may alias anything, like the U32 family in util/access.h). */
typedef float HG_MAY_ALIAS w7m_f32;
#define W7M_F(p, off) (*(w7m_f32 *)(BYTES(p) + (off)))
static inline float W7m_Float(uint32_t bits)
{
    union {
        uint32_t u;
        float f;
    } v;
    v.u = bits;
    return v.f;
}
static inline uint32_t W7m_Bits(float f)
{
    union {
        float f;
        uint32_t u;
    } v;
    v.f = f;
    return v.u;
}
#endif

#endif
