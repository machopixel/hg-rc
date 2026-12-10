#include "../world/cell_insert.h"
#include "../data/animpair.h"
#include "../view/view.h"
#include "../util/access.h"
#include "../data/sim9.h"
#include "anim_frame.h"
#include "../util/rect_scale_5.h"

/* Signed (num << 16) / den truncated toward zero, as the original's cdq/shld/idiv does (it traps where this wraps). */
static int32_t DivShifted16(int32_t num, int32_t den)
{
    uint32_t nmag = num < 0 ? 0u - (uint32_t)num : (uint32_t)num;
    uint32_t dmag = den < 0 ? 0u - (uint32_t)den : (uint32_t)den;
    uint64_t n = (uint64_t)nmag << 16;
    uint64_t rem = 0, quot = 0;
    int i;

    if (dmag == 0)
        return 0;
    for (i = 47; i >= 0; i--) {
        rem = (rem << 1) | ((n >> i) & 1);
        if (rem >= dmag) {
            rem -= dmag;
            quot |= (uint64_t)1 << i;
        }
    }
    return (num < 0) != (den < 0) ? (int32_t)(0u - (uint32_t)quot) : (int32_t)(uint32_t)quot;
}

/* the rect record whole (the original's five dwords on 32-bit) */
static void CopyRect(ScreenRect *dst, const ScreenRect *src)
{
    *dst = *src;
}

// FUNCTION: HGSIM 0x1008f867
ScreenRect *__cdecl Anim_FrameRectAlt(int flip, const AnimPair *pair)
{
    AnimPairState *n = pair->state;
    const AnimPairSetup *o = pair->setup;
    ScreenRect *out = 0;
    uint32_t state = n->state;

    if (state == 1) {
        ScreenRect *a, *b;
        int32_t skipA, skipB;

        out = o->out;
        if (flip == 0) {
            a = o->rectA;
            b = o->rectB;
            skipA = 1;
            skipB = 2;
        } else {
            a = o->rectB;
            b = o->rectA;
            skipA = 2;
            skipB = 1;
        }
        if (n->prevState == 0) {
            CopyRect(out, a);
            n->time = 0;
        } else {
            int32_t t;

            n->time = n->time + g_frameTime;
            t = DivShifted16((int32_t)n->time, o->duration);
            if (t >= 0x10000) {
                CopyRect(out, b);
                n->time = 0;
                state = 0;
            } else if (t <= 0x8000) {
                CopyRect(out, a);
                /* t * 0x20000 >> 16 (imul, shrd, adc) */
                Rect_Interpolate(a, b, out,
                                 (int32_t)((uint32_t)t * 2u), skipA);
            } else {
                CopyRect(out, b);
                Rect_Interpolate(a, b, out,
                                 (int32_t)(((uint32_t)t - 0x8000u) * 2u), skipB);
            }
        }
    }
    n->prevState = n->state;
    n->state = state;
    return out;
}
