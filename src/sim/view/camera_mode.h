/*
 * Functions at 0x1004131b..0x1004ff72.
 */
#ifndef HG_SIM_UNSORTED_1004_W6E_H
#define HG_SIM_UNSORTED_1004_W6E_H
#include "../gfx/resource_load.h"

#include <stdint.h>
#include "../util/access.h"
#include "../libm/hg_math.h"
#include "../net/net_on_8.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* C library fabs (double in, st(0) out). */
#define W6E_CALL_100fcb70 hg_fabs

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
/*
 * Steps the index [0x1015ef18] over the [0x1015dc64] entries of the table at 0x109e8b40 (reset: to the current one
 * [0x1017b8c8]; else forward or back), wrapping around, and stores the entry in [0x1015ef14]; entries with flag 0x4800
 * at +0x1c are skipped by stepping again. Sets [g_cameraState.view] to -1.
 */
void __cdecl Camera_StepTarget(int forward, int reset);
/*
 * Fills six dwords from the entry [0x1015ef14] (all 0 when there is none): x/y/z from +0x64..0x6c and a/b/c from
 * +0x58..0x60; when the entry has a sub-object at +0x4c, a/b/c are its transformed point and x/y/z come from it.
 */
void __cdecl Camera_TargetPoint(uint32_t *x, uint32_t *y, uint32_t *z, uint32_t *a, uint32_t *b, uint32_t *c);

void __cdecl Camera_ModeOrbit(float *a, float *b, uint32_t *c, uint32_t *d, uint32_t *e, uint32_t *f);

void __cdecl Camera_PathSetKey(int index);

void __cdecl Camera_ModeChase(void);
#endif
