#include "unit_pick.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "fns_1001.h"
#include "hudobj_fill.h"
#include "image_load.h"
#include "unit_anim.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../crt/crt_f.h"
#include "../world/bits_of.h"
#include "anim_record.h"
#include "../files/crt_f.h"
#include "group_give.h"
#include "anim_step.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/consts9.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
static const float g_unitKFour = 4.0f;  /* (was 0x1011113c) */
static const float g_unitK65536 = 65536.0f;  /* (was 0x10111144) */
static const float g_unitK65 = 65.0f;  /* (was 0x1011110c) */
static const float g_unitK5 = 5.0f;  /* (was 0x10111138) */
static const float g_unitK0Point0015625 = 0.00156250002f;  /* (was 0x10111148) */

/* A float given by its bits (the original moves these constants as dwords). */
static float W8t_Float(uint32_t bits)
{
    union { uint32_t u; float f; } v;

    v.u = bits;
    return v.f;
}

// FUNCTION: HGSIM 0x1001412d
float __cdecl Ai_TurnStep(UnitPtr obj, float limit)
{
    int chosen = 0;
    GearPtr block = obj->gearRec;
    float step = obj->control->at008.f32;
    float turn = (float)W8T_FABS_1001((double)Unit_HeadingError(obj));
    double t;

    if (obj->kind.s32 == 1 && obj->orderState.s16 == 5 && Group_LeaderBit0(obj) != 0)
        chosen = 1;
    if (obj->kind.s32 == 1 && obj->orderState.s16 == 8 && obj->at224.u32 == 0x100 && obj->at228 == 1)
        chosen = 1;
    if (obj->orderState.s16 != 3 && obj->orderState.s16 != 2 && obj->kind.s32 == 1 && (block->flags & 1) == 0 &&
        block->at607 == 0 && chosen != 0 && (double)obj->targetRange.f32 > (double)limit) {
        step = W8t_Float(0x3acccccd);
        if (!((double)turn >= (double)g_unitK5))
            obj->control->at056 = 1;
        return step;
    }
    if (obj->kind.s32 == 1 && (block->flags & 1) != 0 && chosen == 0)
        return W8t_Float(0);
    if ((double)limit * (double)g_unitKFour < (double)obj->targetRange.f32)
        step = W8t_Float(0x3c800000);
    else if ((double)limit * (double)g_unitKTwo < (double)obj->targetRange.f32)
        step = W8t_Float((block->flags & 1) != 0 ? 0x3c4ccccd : 0x3c800000);
    else if ((double)obj->targetRange.f32 < (double)limit)
        step = W8t_Float(0);
    else
        step = W8t_Float((block->flags & 1) != 0 ? 0x3b800000 : 0x3c4ccccd);
    if ((block->flags & 1) != 0 && (double)turn > (double)g_unitK5)
        step = W8t_Float(0);
    if (obj->kind.s32 == 2 || obj->kind.s32 == 8)
        step = W8t_Float(0x3c800000);
    t = W8T_FABS_1001((double)step - (double)g_unitKZero);
    if (t >= (double)g_unitKTiny &&
        W8T_FABS_1001((double)obj->control->at00c.f32) > (double)g_unitK45) {
        double v = (double)g_unitK0Point015625 -
                   W8T_FABS_1001((double)obj->control->at00c.f32) / (double)g_unitKOneAndHalf / (double)g_unitK65536;

        step = (float)v;
        if (!(v >= (double)g_unitK0Point0015625))
            step = W8t_Float(0x3acccccd);
    }
    if ((double)obj->gearRec->throttle.f32 > (double)g_unitK65)
        step = (float)((double)step / (double)g_unitKTwo);
    if (!((double)step >= (double)g_unitK0Point0015625))
        step = W8t_Float(0);
    if (obj->kind.s32 == 2 || obj->kind.s32 == 8) {
        t = W8T_FABS_1001((double)step - (double)g_unitKZero);
        if (!(t >= (double)g_unitKTiny))
            step = W8t_Float(0x3c4ccccd);
    }
    return step;
}
