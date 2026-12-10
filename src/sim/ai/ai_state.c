/*
 * Unit state steps and probes (game logic). The x87 originals run with the Windows control word 0x27f (53-bit
 * mantissa); every float operation below is written in the same order and with the same rounding points
 * (float stores) so that SSE2 doubles give the same bits. The x87 compares are written so that a NaN takes the
 * same branch as in the original (fcomp sets C0 and C3 for unordered operands).
 */
#include <string.h>
#include "../data/segment.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "ai_state.h"
#include "unit_can_2.h"
#include "unit_closing.h"
#include "tar_entry.h"
#include "ai_check.h"
#include "ai_aim.h"
#include "ai_entry.h"
#include "../util/access.h"
#include "../util/util.h"
#include "mono_show.h"
#include "image_load.h"
#include "image_free.h"
#include "audio_mission.h"
#include "../world/collide_nearest.h"
#include "../misc/fns.h"
#include "../misc/fns_1004.h"
#include "../fx/vec_length.h"
#include "../world/gear_copy.h"
#include "segment_compute.h"
#include <stdint.h>
#include "segment_advance.h"
#include "../world/node_world.h"
#include "../view/mat3x4_invert.h"
#include "../sound/mono_show.h"
#include "sight_has.h"
#include "hud_draw.h"
#include "ai_state_2.h"
#include "../data/collide.h"
#include "../data/states.h"
#include "../data/debris.h"
#include "../data/entries.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "entry_claim.h"
#include "group_leader_3.h"
#include "unit_set_6.h"
#include "../misc/sight_can.h"
#include "../misc/sight_has.h"
#include "../util/segment_advance.h"
#include "../util/segment_compute.h"
#include "../util/segment_copy.h"
#include "../util/vec_length.h"
#include "../world/box_set.h"
static const float g_state6000 = 6000.0f;  /* (was 0x1012bb54) */
static const float g_state45 = 45.0f;  /* (was 0x1012bbbc) */
static const float g_state15000B = 15000.0f;  /* (was 0x1012bbc4) */

#ifdef __GNUC__
typedef float __attribute__((may_alias)) w7p_f32;
#else
typedef float w7p_f32;
#endif

#define CLOCK ((s32a)g_simTime)
#define RECORD(unit) (unit)->control

static uint32_t bits_of(float f)
{
    uint32_t u;

    memcpy(&u, &f, 4);
    return u;
}

/* fchs: the sign bit flipped (also of a NaN; written on the bits so that the compiler cannot turn -a + b into
 * b - a, which keeps the NaN's sign). */
static float negated(float f)
{
    uint32_t u = bits_of(f) ^ 0x80000000u;

    memcpy(&f, &u, 4);
    return f;
}

static int32_t ftol(double value)
{
    return (int32_t)(int64_t)value;
}

/* Ai_FireTick(unit, Unit_HeadingError(unit)): the angle goes through a float store. */
static void turn(UnitPtr unit)
{
    Ai_FireTick(unit, bits_of(Unit_HeadingError(unit)));
}

// FUNCTION: HGSIM 0x100c0bdd
int __cdecl Ai_StateAttack(UnitPtr unit, int16_t key)
{
    int result = 0;

    Unit_SetTargetKey(unit, key);
    turn(unit);
    switch (unit->orderStep.s32) {
    case 0:
        if (Ai_ClimbAllowed(unit, 0x28) != 0 && Ai_ShouldClimb(unit) != 0) {
            Unit_SetJumpjetEnabled(unit, 1);
        } else {
            Unit_SetJumpjetEnabled(unit, 0);
            unit->orderStep.u32 = 1;
            if (Ai_ClimbAllowed(unit, 0x14) != 0 && Rand_Mod(4) == 0)
                unit->aiNext.u32 = 5;
            unit->orderTimer.u32 = (uint32_t)CLOCK + 0xb5;
        }
        break;
    case 1:
        if (CLOCK > unit->orderTimer.s32) {
            unit->orderStep.u32 = 2;
            Unit_SetJumpjetEnabled(unit, 0);
        } else {
            Unit_SetJumpjetEnabled(unit, 1);
        }
        Ai_HeadingSpeed(unit);
        break;
    case 2:
        if (Unit_FallCheck(unit) != 0)
            result = 1;
        break;
    }
    return result;
}

// FUNCTION: HGSIM 0x100c0dd7
int __cdecl Ai_StateEngage(UnitPtr unit, int16_t key)
{
    float angle;
    float limit;
    GearPtr block;
    int16_t nearby;
    int result;

    Unit_SetTargetKey(unit, key);
    angle = Unit_HeadingError(unit);
    Ai_FireTick(unit, bits_of(angle));
    result = (unit->at080 != 0 || unit->gearRec->at4f4 != 0) ? 1 : 0;
    if (unit->orderStep.s32 == 2)
        return result;
    angle = (float)W7P_FABS((double)angle);
    (void)*(volatile u32a *)(uintptr_t)(UADDR(PTRTAB((int32_t)key & 0xff), gearRec));
    block = unit->gearRec;
    nearby = (angle > block->at534.f32 && (double)g_stateThree * block->at534.f32 > angle) ? 1 : 0;
    if (unit->targetRange.f32 > g_stateThousand) {
        float rate = Unit_ClosingRate(unit);

        limit = unit->targetRange.f32 > g_state6000 ? 36.0f : 9.0f;
        if (rate > limit)
            Unit_SetJumpjetForward(unit, nearby);
        else
            Unit_SetJumpjetForward(unit, nearby == 0);
        Unit_SetJumpjetEnabled(unit, 1);
        if (Ai_ClimbAllowed(unit, 0x28) == 0)
            result = 1;
    } else {
        if ((int8_t)(RECORD(unit))->jumpjetEnabled != 0)
            unit->orderStep.u32 = unit->orderStep.u32 + 1;
        Unit_SetJumpjetEnabled(unit, 0);
        (RECORD(unit))->jumpjetFireForward = 0;
        (RECORD(unit))->jumpjetFireBackward = 0;
    }
    return result;
}

static int search_step(UnitPtr unit, int mode)
{
    int result = 0;
    int32_t state = unit->orderStep.s32;

    switch (state) {
    case 1: {
        int index;

        unit->orderValue.u32 = unit->orderValue.u32 + 0x2710;
        index = Ai_EntryNearPartner(unit, bits_of((float)unit->orderValue.s32), mode);
        if (index >= 0 && index < g_entries.count) {
            state = 2;
            unit->coverEntry.u32 = (uint32_t)index;
        } else {
            state = 1;
        }
        break;
    }
    case 2:
        if (Ai_CoverStep(unit, Entry_Get((int)unit->coverEntry.u32), (uint32_t *)(UADDR(unit, at224))) == 1)
            state = 3;
        else
            state = 1;
        break;
    case 3:
        state = 0;
        result = 1;
        break;
    default:
        result = -1;
        state = 0;
        break;
    }
    Unit_SetTargetKey(unit, unit->partnerKey.s16);
    turn(unit);
    unit->orderStep.s32 = state;
    return result;
}

// FUNCTION: HGSIM 0x100c145b
int __cdecl Ai_StateSearchNear(UnitPtr unit, int16_t key)
{
    (void)key;
    return search_step(unit, 1);
}

// FUNCTION: HGSIM 0x100c1609
int __cdecl Ai_StateSearchFar(UnitPtr unit, int16_t key)
{
    (void)key;
    return search_step(unit, 2);
}

// FUNCTION: HGSIM 0x100c1c67
int __cdecl Ai_StateCloseIn(UnitPtr unit, int16_t key)
{
    int result;
    GearPtr block = unit->gearRec;

    Unit_SetTargetKey(unit, key);
    if (unit->orderStep.s32 == 1) {
        if (block->at514.s32 <= 0 || !(unit->targetRange.f32 >= g_state5000)) {
            result = -1;
        } else {
            unit->orderStep.u32 = 2;
            result = 0;
        }
    } else if (unit->orderStep.s32 == 2) {
        if (Unit_ContactTest(unit) == 0) {
            Ai_HeadingSpeed(unit);
            (RECORD(unit))->at008.u32 = 0x3c800000;
        }
        if (!(unit->targetRange.f32 > g_state5000)) {
            (RECORD(unit))->jumpjetEnabled = 1;
            block->at518 = 1;
            unit->orderStep.u32 = 3;
            unit->orderTimer.u32 = (uint32_t)CLOCK + 0x5a8;
        }
        result = 0;
    } else if (unit->orderStep.s32 == 3) {
        if ((int8_t)(RECORD(unit))->jumpjetEnabled == 1)
            (RECORD(unit))->jumpjetEnabled = 0;
        if (CLOCK >= unit->orderTimer.s32) {
            block->at518 = 0;
            unit->orderStep.u32 = 4;
            unit->orderTimer.u32 = 0;
            result = 1;
        } else {
            if (CLOCK >= unit->orderTime.s32)
                unit->orderTime.u32 = (uint32_t)CLOCK + 0xb5;
            result = 0;
        }
    } else {
        if ((int8_t)(RECORD(unit))->jumpjetEnabled == 1) {
            (RECORD(unit))->jumpjetEnabled = 0;
            block->at518 = 0;
        }
        result = -1;
    }
    turn(unit);
    return result;
}

// FUNCTION: HGSIM 0x100c1e69
int __cdecl Ai_StateBackOff(UnitPtr unit, int16_t key)
{
    int result;
    GearPtr block = unit->gearRec;

    Unit_SetTargetKey(unit, key);
    if (unit->orderStep.s32 == 1) {
        if (block->at514.s32 <= 0 || unit->targetRange.f32 > g_stateThousand) {
            result = -1;
        } else {
            unit->orderStep.u32 = 2;
            unit->orderValue.u32 = (uint32_t)CLOCK + 0x2d4;
            (RECORD(unit))->at059 = 1;
            result = 0;
        }
    } else if (unit->orderStep.s32 == 2) {
        if (Unit_ContactTest(unit) == 0) {
            Ai_HeadingSpeed(unit);
            (RECORD(unit))->at008.u32 = 0x3c800000;
        }
        if (CLOCK >= unit->orderValue.s32) {
            (RECORD(unit))->jumpjetEnabled = 1;
            block->at518 = 1;
            unit->orderStep.u32 = 3;
            unit->orderTimer.u32 = (uint32_t)CLOCK + 0x5a8;
        }
        result = 0;
    } else if (unit->orderStep.s32 == 3) {
        if ((int8_t)(RECORD(unit))->jumpjetEnabled == 1)
            (RECORD(unit))->jumpjetEnabled = 0;
        if (CLOCK >= unit->orderTimer.s32) {
            block->at518 = 0;
            unit->orderStep.u32 = 4;
            unit->orderTimer.u32 = 0;
            (RECORD(unit))->at059 = 0;
            result = 1;
        } else {
            if (CLOCK >= unit->orderTime.s32)
                unit->orderTime.u32 = (uint32_t)CLOCK + 0xb5;
            result = 0;
        }
    } else {
        if ((int8_t)(RECORD(unit))->jumpjetEnabled == 1) {
            (RECORD(unit))->jumpjetEnabled = 0;
            block->at518 = 0;
        }
        (RECORD(unit))->at059 = 0;
        result = -1;
    }
    turn(unit);
    return result;
}

static void stop_record(UnitPtr unit)
{
    (RECORD(unit))->at056 = 0;
    (RECORD(unit))->at008.u32 = 0;
    (RECORD(unit))->at059 = 0;
}

// FUNCTION: HGSIM 0x100c209c
int __cdecl Ai_StateCrouch(UnitPtr unit, int16_t key)
{
    int result = 0;

    Unit_SetTargetKey(unit, key);
    turn(unit);
    if (unit->orderStep.s32 == 1) {
        (RECORD(unit))->at008.u32 = 0x3b800000;
        (RECORD(unit))->at059 = 1;
        unit->orderStep.u32 = 2;
        unit->orderTimer.u32 = (uint32_t)CLOCK + 0xb5;
    } else if (unit->orderStep.s32 == 2) {
        if (CLOCK >= unit->orderTimer.s32) {
            (RECORD(unit))->at056 = 1;
            unit->orderStep.u32 = 3;
            unit->orderTimer.u32 = (uint32_t)CLOCK + 0x17feb;
        }
    } else if (unit->orderStep.s32 == 3) {
        if (Unit_ContactTest(unit) == 0) {
            Ai_HeadingSpeed(unit);
            (RECORD(unit))->at008.u32 = 0x3c800000;
            if (CLOCK >= unit->orderTimer.s32) {
                stop_record(unit);
                unit->orderTimer.u32 = 0;
                unit->orderStep.u32 = 4;
                result = 1;
            }
        } else {
            stop_record(unit);
            unit->orderTimer.u32 = 0;
            unit->orderStep.u32 = 4;
            result = -1;
        }
    } else {
        stop_record(unit);
        result = -1;
    }
    return result;
}

/* 1 when the probe at height h must stop: the float g_collide.best[1] below 0.766, or |h - unit +0x7c| above 2000. */
static int probe_blocked(float h, UnitPtr unit)
{
    int steep = !(g_collide.best[1].f >= g_state0Point766);
    int far = W7P_FABS((double)h - unit->at07c.f32) > (double)g_state2000;

    return steep != 0 || far != 0;
}

// FUNCTION: HGSIM 0x100c292c
int __cdecl Unit_HeightProbe(Segment *seg, UnitPtr unit)
{
    Segment part;
    float h = (float)Cell_TestPoint(seg->endX.f32, seg->endY.f32, seg->endZ.f32);

    if (probe_blocked(h, unit)) {
        unit->at24e.u32 = seg->endX.u32;
        unit->at252.u32 = seg->endY.u32;
        unit->at256.u32 = seg->endZ.u32;
        return 1;
    }
    Segment_Copy(&part, seg);
    Segment_PointAt(&part, unit->speedScale.f32);
    h = (float)Cell_TestPoint(part.endX.f32, part.endY.f32, part.endZ.f32);
    if (probe_blocked(h, unit)) {
        unit->at24e.u32 = part.endX.u32;
        unit->at252.u32 = part.endY.u32;
        unit->at256.u32 = part.endZ.u32;
        return 1;
    }
    return 0;
}

static int direction(int side, int16_t dir)
{
    return side >= 0 ? (int)dir : (0x10 - (int)dir) % 16;
}

// FUNCTION: HGSIM 0x100c31a6
void __cdecl Unit_ProbeSegment(UnitPtr unit, Segment *seg, int side, int16_t dir, float scale, int flag)
{
    GearPtr block = unit->gearRec;
    const float *m = Node_WorldMatrix(unit->node);
    float x = Side_Offset(direction(side, dir))->x.f;
    float z = Side_Offset(direction(side, dir))->z.f;
    float y = 0.0f;
    float sx, sy, sz;

    if (x < g_stateZero || x > g_stateZero)
        x = (float)((double)scale / x);
    if (z < g_stateZero || z > g_stateZero)
        z = (float)((double)scale / z);
    Mat3x4_TransformPoint(m, &x, &y, &z);
    if (flag != 0) {
        if (side >= 0)
            sx = (float)((double)block->radius.f32 - g_stateOne);
        else
            sx = (float)((double)negated(block->radius.f32) + g_stateOne);
        sz = 0.0f;
        Mat3x4_TransformPoint(m, &sx, &y, &sz);
        sy = unit->posY.f32;
    } else {
        sy = unit->posY.f32;
        sx = unit->posX.f32;
        sz = unit->posZ.f32;
    }
    Box_Set(seg, sx, sy, sz, x, sy, z);
    if (Vec_Length((float)((double)x - sx), 0.0f, (float)((double)z - sz)) > (double)g_state3000)
        Segment_ComputeLength(seg);
    else
        Segment_Compute(seg);
}

// FUNCTION: HGSIM 0x100c3d16
int16_t __cdecl Ai_ChooseSide(UnitPtr unit)
{
    int16_t key = unit->partnerKey.s16;
    UnitPtr record;
    double angle;
    int32_t k;

    if (key <= 0)
        return 0;
    if ((key & 0x200) == 0)
        return 0;
    record = PTRTAB((int32_t)key & 0xff);
    angle = (double)Unit_BearingTo((void *)(uintptr_t)record, (int16_t)(unit->number.u32 | 0x200)) / g_state45;
    k = ftol(angle + g_stateHalf);
    if (k >= 8)
        k = 0;
    if (k == 0 || k == 1 || k == 7) {
        if (k == 0) {
            k = Rand_Mod(2) != 0 ? 2 : 6;
            if ((int8_t)unit->at270[k] != 0)
                k = k != 2 ? 2 : 6;
        }
        if (k == 1)
            k = 3;
        if (k == 7)
            k = 5;
    } else {
        int found = 0;
        int j;

        if (k > 4) {
            for (j = 6; j > 3 && found == 0; j--)
                if ((int8_t)record->at270[j] == 0)
                    found = 1;
            j++;
        } else {
            for (j = 2; j < 5 && found == 0; j++)
                if ((int8_t)record->at270[j] == 0)
                    found = 1;
            j--;
        }
        k = j;
    }
    return (int16_t)(k << 1);
}

/* Squared distance of the positions (+0x58..+0x60) of a and b against 15000 * 15000, as the x87 code does it. */
static int within_range(UnitPtr a, UnitPtr b)
{
    float dz = (float)((double)a->posZ.f32 - b->posZ.f32);
    float dy = (float)((double)a->posY.f32 - b->posY.f32);
    double dx = (double)a->posX.f32 - b->posX.f32;
    float dxf = (float)dx;
    double sum = dx * dxf;

    sum = sum + (double)dy * dy;
    sum = sum + (double)dz * dz;
    return (double)g_state15000B * g_state15000B >= sum;
}

// FUNCTION: HGSIM 0x100c4a1f
int __cdecl Ai_TargetInRangeOwn(UnitPtr unit)
{
    int slot;
    int index = Unit_NextTargetSlot(unit, &slot);
    UnitPtr other;

    if (index == -1)
        return 0;
    other = PTRTAB(index);
    if (((other->selection.u32 & 0x200) != 0 && (other->selection.u32 & 0xff) == unit->number.u32)
        || ((other->partnerKey.u16 & 0x200) != 0 && (other->partnerKey.u16 & 0xffu) == unit->number.u32)) {
        if (within_range(other, unit))
            return Sight_CanSeeTarget((void *)(uintptr_t)other, 1);
        return 0;
    }
    unit->at20c[slot] = 0xffffffffu;
    return 0;
}

// FUNCTION: HGSIM 0x100c4b67
int __cdecl Ai_TargetInRangeOther(UnitPtr unit)
{
    int result = 0;

    if (g_netActive != 0) {
        int i;

        for (i = 0; i < g_unitCount && result == 0; i++) {
            UnitPtr other = PTRTAB(i);

            if (other->driver.s32 == 1 || other->driver.s32 == 0) {
                int owner = Unit_SideOf((int)other->number.u32);

                if (owner != Unit_SideOf((int)unit->number.u32) && within_range(other, unit))
                    result = Sight_HasClearShot((void *)(uintptr_t)other, unit, 1);
                else
                    result = 0;
            } else {
                result = 0;
            }
        }
    } else {
        UnitPtr other = PTRTAB(g_playerSelf);
        int owner = Unit_SideOf((int)other->number.u32);

        if (owner != Unit_SideOf((int)unit->number.u32)) {
            if (within_range(other, unit))
                result = Sight_HasClearShot((void *)(uintptr_t)other, unit, 1);
            else
                result = 0;
        }
    }
    return result;
}
