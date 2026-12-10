#include "../data/segment.h"
#include "hud_draw.h"
#include "../data/modelobject.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../view/view.h"
#include "image_load.h"
#include "../world/collide_segment.h"
#include "../menu/rect_scale.h"
#include "target_node.h"
#include <stdint.h>
#include "ai_set.h"
#include "ai_entry.h"
#include "ai_state.h"
#include "../libm/hg_math.h"
#include "../data/states.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "target_flags.h"
#include "../platform/window_after.h"
#include "../util/math_clamp.h"
#include "../util/vec_bearing.h"
#include "../world/obj_on.h"
static const float g_stateTwo = 2.0f;  /* (was 0x1012bb8c) */
static const float g_stateFour = 4.0f;  /* (was 0x1012bb98) */
static const float g_state819Point2 = 819.200012f;  /* (was 0x1012bb94) */
static const float g_state409Point6 = 409.600006f;  /* (was 0x1012bb9c) */
static const float g_state200 = 200.0f;  /* (was 0x1012bba0) */
static const float g_state1Point1 = 1.10000002f;  /* (was 0x1012bb88) */
static const float g_state0Point3 = 0.300000012f;  /* (was 0x1012bb90) */

/* sqrt and fabs from OpenLibm (hg_sqrt, hg_fabs), in place of the DLL's C library. */
#define W12_SQRT hg_sqrt
#define W12_FABS hg_fabs

typedef union {
    float f;
    uint32_t u;
} W12ContactBits;

/* fcomp's "equal" flag: equal, or unordered (NaN) */
static int W12_EqualOrNaN(float a, float b)
{
    return !(a < b) && !(a > b);
}

/* Unit_IsVehicleKind rejects the unit's type and Unit_HeightProbe reports a hit with the probe segment */
static int W12_ContactOnly(UnitPtr unit, Segment *seg)
{
    return Unit_IsVehicleKind(unit->kind.s32) == 0 && Unit_HeightProbe(seg, unit) != 0;
}

// FUNCTION: HGSIM 0x100c2ae5
int __cdecl Unit_ContactTest(UnitPtr unit)
{
    Segment seg;
    MdlPtr found = 0;   /* start value: nothing hit when only Unit_HeightProbe reports a hit */
    float sum = 0.0f;
    int hit = 0;
    int16_t i;
    GearPtr rec = unit->gearRec;
    CtrlPtr block = unit->control;
    W12ContactBits v;

    if (W12_EqualOrNaN(rec->at4d4.f32, g_stateZero))
        return 0;
    if (unit->at25e.s16 == 0 && W12_EqualOrNaN(block->at008.f32, g_stateZero))
        return 0;
    if ((int8_t)block->at059 != 0)
        return 0;
    if (unit->at25a.s32 > (int32_t)g_simTime)
        return unit->at24a != 0;
    if (unit->at25e.s16 == 0) {
        double speed = W12_SQRT(((double)rec->at548.f32 * (double)rec->at548.f32 +
                                 (double)rec->at54c.f32 * (double)rec->at54c.f32) +
                                (double)rec->at550.f32 * (double)rec->at550.f32);

        unit->at260.f32 = (float)(speed / (double)g_state7Point7);
        switch (unit->kind.s32) {
        case 10:
            unit->at260.f32 = (float)((double)unit->at260.f32 * (double)g_state1Point1);
            break;
        case 4:
            unit->at260.f32 = (float)((double)unit->at260.f32 / (double)g_stateTwo);
            break;
        case 1:
        case 9:
            unit->at260.f32 = (float)((double)unit->at260.f32 / (double)g_stateThree);
            break;
        }
        if (!(unit->at260.f32 >= g_state0Point3))
            unit->at260.u32 = 0x3e99999au;
    }
    for (i = 0; i < 4; i++) {
        float scale = (float)((double)unit->at260.f32 * (double)g_state5000);

        Unit_ProbeSegment(unit, &seg, (int)unit->at25e.s16, i, scale, 0);
        if (Collide_SegmentCells(&seg, &found, unit->number.s32) == 0 && Unit_FindNearby(&seg, &found, unit->number.u32, 1) == 0) {
            hit = W12_ContactOnly(unit, &seg);
            if (hit == 0) {
                if (i == 0 && !((double)W12_FABS((double)Unit_HeadingError(unit)) > (double)g_stateOne)) {
                    unit->at24a = 0;
                    unit->at25e.u16 = 0;
                }
                if (i == 0 && unit->at25e.s16 != 0) {
                    Unit_ProbeSegment(unit, &seg, -(int)unit->at25e.s16, 1, scale, 1);
                    if (Collide_SegmentCells(&seg, &found, unit->number.s32) == 0 &&
                        Unit_FindNearby(&seg, &found, unit->number.u32, 1) == 0) {
                        hit = W12_ContactOnly(unit, &seg);
                        if (hit == 0)
                            break;
                    }
                    if (found != 0 && Obj_OnSteepGround(found) == 0)
                        sum = (float)((double)(int32_t)unit->at25e.s16 * (double)g_state409Point6 + (double)sum);
                }
                break;
            }
        }
        if (found == 0 || Obj_OnSteepGround(found) != 0)
            break;
        if (unit->kind.s32 == 8)
            unit->at242.f32 = (float)((double)unit->at242.f32 + (double)g_stateThousand);
        if (unit->at25e.s16 == 0) {
            if (hit != 0) {
                unit->at25e.u16 = (uint16_t)Vec_BearingDiff(unit, unit->at24e.f32, unit->at252.f32, unit->at256.f32,
                                                         unit->posX.f32, unit->posY.f32, unit->posZ.f32);
            } else {
                unit->at25e.u16 = (uint16_t)Unit_BearingToObj(unit, found, unit->posX.f32,
                                                         unit->posY.f32, unit->posZ.f32);
                unit->at24a = found;
            }
        }
        sum = (float)((double)(int32_t)unit->at25e.s16 * (double)g_state819Point2 / (double)g_stateFour +
                      (double)sum);
    }
    if (!W12_EqualOrNaN(sum, g_stateZero)) {
        sum = Math_ClampSymmetric_100c351c(sum, g_state819Point2);
        v.f = sum;
        block->at00c.u32 = v.u;
        if (unit->number.u32 == g_playerSelf) {
            v.u = unit->orderStep.u32;
        } else {
            v.u = i == 0 ? 0x3c800000u : 0x3b800000u;
            if (hit != 0) {
                Window_AfterMessageNone();
                v.u = 0x3acccccdu;
            }
            if ((rec->flags & 1) != 0)
                v.u = 0;
        }
        block->at008.u32 = v.u;
        if (unit->kind.s32 == 6) {
            block->at008.u32 = 0;
            block->at00c.u32 = 0;
        }
    } else if (unit->kind.s32 == 8) {
        if (unit->at242.f32 > g_stateTiny)
            unit->at242.f32 = (float)((double)unit->at242.f32 - (double)g_state200);
        if ((unit->at242.u32 & 0x80000000u) != 0)
            unit->at242.u32 = 0;
    }
    Unit_SetNextTick(unit);
    return W12_EqualOrNaN(sum, g_stateZero) ? 0 : 1;
}