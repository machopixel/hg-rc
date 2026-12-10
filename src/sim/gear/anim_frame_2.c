#include "../view/view.h"
#include "../data/animpair.h"
#include "../world/camera_load.h"
#include "../util/access.h"
#include "../data/world.h"
#include "../data/sim9.h"
#include "anim_frame_2.h"
#include "../util/rect_scale_5.h"

/* Signed (num << 16) / den truncated toward zero, as the original's cdq/shld/idiv does. */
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

// FUNCTION: HGSIM 0x1008f747
ScreenRect *__cdecl Anim_FrameRect(int flip, const AnimPair *pair)
{
    AnimPairState *n = pair->state;
    const AnimPairSetup *o = pair->setup;
    ScreenRect *out = 0;
    uint32_t state = n->state;

    if (state == 1) {
        ScreenRect *start, *end;

        out = o->out;
        if (flip == 0) {
            start = o->rectA;
            end = o->rectB;
        } else {
            start = o->rectB;
            end = o->rectA;
        }
        if (n->prevState == 0) {
            CopyRect(out, start);
            n->time = 0;
        } else {
            int32_t t;

            n->time = n->time + g_frameTime;
            t = DivShifted16((int32_t)n->time, o->duration);
            if (t >= 0x10000) {
                CopyRect(out, end);
                n->time = 0;
                state = 0;
            } else {
                Rect_Interpolate(start, end, out, t, 0);
            }
        }
    }
    n->prevState = n->state;
    n->state = state;
    return out;
}
