#include "ai_state_2.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "fns_100c.h"
#include "nav_remove.h"
#include "target_node.h"
#include "unit_can_2.h"
#include <stdint.h>
#include "unit_closing.h"
#include "ai_set.h"
#include "target_step.h"
#include "ai_state.h"
#include "mono_show.h"
#include "hudobj_fill.h"
#include "image_load.h"
#include "image_free.h"
#include "audio_mission.h"
#include "radio_expire.h"
#include "../world/cell_for.h"
#include "../misc/fns.h"
#include "../util/util.h"
#include "../libm/hg_math.h"
#include "../sound/mono_show.h"
#include "unit_pick.h"
#include "hud_draw.h"
#include "../data/states.h"
#include "../data/entries.h"
#include "../data/sim9.h"
#include "entry_claim.h"
#include "nav_add.h"
#include "unit_set_6.h"
#include "../misc/sight_can.h"
#include "../util/vec_normalise_2.h"
#include "../weapon/weapon_range_2.h"
static const float g_state8000 = 8000.0f;  /* (was 0x1012bb44) */
static const double g_state5B = 5.0;  /* (was 0x1012bb38) */
static const float g_state50 = 50.0f;  /* (was 0x1012bb30) */
static const float g_state4500 = 4500.0f;  /* (was 0x1012bb2c) */
static const double g_state15000 = 15000.0;  /* (was 0x1012bb58) */

/* The record of the unit (+0x54) and its float +8. */
static void W8z_SetRecordFloat(UnitPtr unit, float value)
{
    unit->control->at008.f32 = value;
}

// FUNCTION: HGSIM 0x100c0670
void __cdecl Ai_MoveToRange(UnitPtr unit, short key)
{
    float speed;
    float limit;
    float value;

    Unit_SetTargetKey(unit, key);
    if (Unit_ContactTest(unit) == 0) {
        value = Ai_TurnStep(unit, Weapon_RangeOf(unit));
        W8z_SetRecordFloat(unit, value);
        speed = Ai_HeadingSpeed(unit);
        Ai_SetTurnSpeed(unit, speed);
    } else {
        speed = Unit_HeadingError(unit);
    }
    if (!((double)unit->at278.s32 >= (double)g_state4500))
        limit = (float)unit->at278.s32;
    else
        limit = W8z_Float(0x458ca000);
    if (!(unit->targetRange.f32 >= limit))
        unit->aiNext.u32 = 10;
    if (Ai_FireTick(unit, W8z_Bits(speed)) == 0 && unit->kind.u32 == 1 && Sight_CanSeeTarget(unit, 1) == 0) {
        if (!((double)unit->at278.s32 >= (double)g_state4500))
            limit = (float)unit->at278.s32;
        else
            limit = W8z_Float(0x458ca000);
        value = Ai_TurnStep(unit, (float)((double)limit + (double)g_state50));
        W8z_SetRecordFloat(unit, value);
    }
}

// FUNCTION: HGSIM 0x100c07c5
void __cdecl Ai_StateHold(UnitPtr unit, short unused)
{
    float speed;
    float value;

    (void)unused;
    Unit_SetTargetKey(unit, unit->partnerKey.s16);
    speed = Unit_HeadingError(unit);
    Ai_FireTick(unit, W8z_Bits(speed));
    if (unit->orderValue.u32 == 0) {
        Unit_SetTargetKey(unit, unit->orderKey.s16);
        if (Unit_ContactTest(unit) == 0) {
            Ai_HeadingSpeed(unit);
            value = Ai_TurnStep(unit, W8z_Float(0x457a0000));
            W8z_SetRecordFloat(unit, value);
        }
        if (!(hg_fabs((double)unit->control->at008.f32 - (double)g_stateZero) >=
              (double)g_stateTiny) &&
            hg_fabs((double)speed) > g_state5B)
            unit->orderValue.u32 = 1;
    }
    if (unit->orderValue.u32 == 1) {
        if (Unit_ContactTest(unit) != 0)
            value = Unit_HeadingError(unit);
        else
            value = Ai_HeadingSpeed(unit);
        if (Ai_SetTurnSpeed(unit, value) == 0)
            unit->control->at008.u32 = 0;
        Unit_SetTargetKey(unit, unit->orderKey.s16);
        if (unit->targetRange.f32 > g_state4500)
            unit->orderValue.u32 = 0;
    }
}

// FUNCTION: HGSIM 0x100c0965
int __cdecl Ai_StateApproach(UnitPtr unit, short key)
{
    int result = 0;
    float speed;
    float value;
    double rate;
    float factor;

    Unit_SetTargetKey(unit, key);
    if (Unit_ContactTest(unit) == 0) {
        speed = Ai_HeadingSpeed(unit);
        value = Ai_TurnStep(unit, W8z_Float(0x45abe000));
        W8z_SetRecordFloat(unit, value);
    } else {
        speed = Unit_HeadingError(unit);
    }
    Ai_FireTick(unit, W8z_Bits(speed));
    rate = (double)Unit_ClosingRate(unit) / (double)g_state7Point7;
    factor = (float)rate;
    if (!(rate >= (double)g_stateOne))
        factor = 1.0f;
    if ((double)factor * (double)g_state8000 >= (double)unit->targetRange.f32)
        result = 1;
    return result;
}

// FUNCTION: HGSIM 0x100c0a2d
int __cdecl Ai_StateFollow(UnitPtr unit, short key)
{
    int result = 0;
    float value;

    Unit_SetTargetKey(unit, key);
    if (Unit_ContactTest(unit) == 0 || Target_NodeOfKey((uint16_t)key) == unit->at24a) {
        Ai_HeadingSpeed(unit);
        value = Ai_TurnStep(unit, 0.0f);
        W8z_SetRecordFloat(unit, value);
    }
    if (!(unit->targetRange2.f32 > g_state2000)) {
        unit->control->at04c = 1;
        result = 1;
    }
    return result;
}

// FUNCTION: HGSIM 0x100c0b1d
int __cdecl Ai_StateGuard(UnitPtr unit, short unused)
{
    float value;

    (void)unused;
    Unit_SetTargetKey(unit, unit->partnerKey.s16);
    value = Unit_HeadingError(unit);
    Ai_FireTick(unit, W8z_Bits(value));
    Unit_SetTargetKey(unit, unit->orderKey.s16);
    if (Unit_ContactTest(unit) == 0) {
        value = Ai_TurnStep(unit, W8z_Float(0x453b8000));
        W8z_SetRecordFloat(unit, value);
        Ai_HeadingSpeed(unit);
    }
    return unit->targetRange.f32 > g_state3000 ? 0 : 1;
}

// FUNCTION: HGSIM 0x100c1049
int __cdecl Ai_StatePatrol(UnitPtr unit, short unused)
{
    float value;

    (void)unused;
    Unit_SetTargetKey(unit, unit->partnerKey.s16);
    if (((int32_t)g_simTime) > unit->orderTimer.s32) {
        if ((double)unit->targetRange.f32 > g_state15000) {
            Nav_ClearOwn(unit);
            Nav_AddAround(unit);
        }
        unit->orderTimer.u32 = g_simTime + 0x5a8u;
    }
    value = Unit_HeadingError(unit);
    Ai_FireTick(unit, W8z_Bits(value));
    Unit_SetTargetKey(unit, unit->orderKey.s16);
    if (Unit_ContactTest(unit) == 0) {
        value = Ai_TurnStep(unit, W8z_Float(0x453b8000));
        W8z_SetRecordFloat(unit, value);
        Ai_HeadingSpeed(unit);
    }
    if (!(unit->targetRange.f32 > g_state3000))
        Unit_SetTargetStep(unit, unit->orderKey.s16);
    return 0;
}

// FUNCTION: HGSIM 0x100c1169
int __cdecl Ai_StateWaypoint(UnitPtr unit, short unused)
{
    float value;

    (void)unused;
    Unit_SetTargetKey(unit, unit->partnerKey.s16);
    value = Unit_HeadingError(unit);
    Ai_FireTick(unit, W8z_Bits(value));
    Unit_SetTargetKey(unit, unit->orderKey.s16);
    if (Unit_ContactTest(unit) == 0) {
        value = Ai_TurnStep(unit, W8z_Float(0x453b8000));
        W8z_SetRecordFloat(unit, value);
        Ai_HeadingSpeed(unit);
    }
    if (!(unit->targetRange.f32 > g_state3000)) {
        Nav_ClearOwn(unit);
        if (unit->partnerKey.u16 == unit->orderKey.u16) {
            if ((unit->partnerKey.u16 & 0x200) != 0)
                Nav_Reach(unit, unit->partnerKey.u16, unit->orderStep.s16, 0x46afc800u);
            else
                Nav_Reach(unit, unit->number.u32 | 0x200u, 1, 0x46afc800u);
        } else {
            Unit_SetTargetKey(unit, unit->partnerKey.s16);
            unit->orderKey.u16 = unit->partnerKey.u16;
        }
    }
    return 0;
}

// FUNCTION: HGSIM 0x100c12d7
int __cdecl Ai_StatePickEntry(UnitPtr unit)
{
    int result = 0;
    float value;
    int entry;
    int step;

    Unit_SetTargetKey(unit, unit->partnerKey.s16);
    value = Unit_HeadingError(unit);
    Ai_FireTick(unit, W8z_Bits(value));
    switch (unit->orderStep.u32) {
    case 1:
        if (g_entries.count <= 0) {
            result = -1;
            break;
        }
        entry = Ai_PickEntry(unit, (void *)(uintptr_t)PTRTAB(unit->partnerKey.u16 & 0xff), 0x46dac000u);
        if (entry >= 0) {
            unit->orderStep.u32 = 2;
            unit->coverEntry.u32 = (uint32_t)entry;
            result = 0;
        } else {
            result = -1;
        }
        break;
    case 2:
        step = Ai_CoverStep(unit, Entry_Get(unit->coverEntry.s32), &unit->at220);
        if (step == 1)
            unit->orderStep.u32 = 3;
        else if (step == 2)
            unit->orderStep.u32 = 1;
        else
            unit->orderStep.u32 = 2;
        break;
    case 3:
        result = 1;
        break;
    default:
        result = -1;
        break;
    }
    return result;
}

// FUNCTION: HGSIM 0x100c18c8
int __cdecl Ai_StateCover(UnitPtr unit)
{
    float value;
    void *entry;

    if (unit->coverEntry.s32 < 0)
        return -1;
    if (Ai_TargetInRange(unit) != 0) {
        Unit_StopAndStand(unit);
        Unit_SetTargetKey(unit, unit->partnerKey.s16);
        value = Unit_HeadingError(unit);
        Ai_FireTick(unit, W8z_Bits(value));
        return -1;
    }
    switch (unit->orderStep.u32 & 0xf) {
    case 1:
        Unit_StopAndStand(unit);
        entry = Entry_Get(unit->coverEntry.s32);
        switch (unit->orderStep.u32 & 0xf0) {
        case 0x10:
            if (Ai_CoverLook(unit, entry, &unit->at224.s32) != 0) {
                unit->orderStep.u32 |= 0x20;
                unit->orderStep.u32 &= ~0x10u;
            } else {
                unit->orderStep.u32 |= 0x10;
                unit->orderStep.u32 &= ~0x20u;
            }
            break;
        case 0x20:
            Unit_SetTargetKey(unit, unit->partnerKey.s16);
            value = Ai_HeadingSpeed(unit);
            if (Ai_FireTick(unit, W8z_Bits(value)) != 0)
                unit->orderValue.u32 += 1;
            break;
        }
        if (unit->orderValue.s32 >= 8 || ((int32_t)g_simTime) >= unit->orderTimer.s32) {
            unit->orderValue.u32 = 0;
            unit->orderTimer.u32 = g_simTime + 0x43eu;
            unit->orderStep.u32 |= 2;
            unit->orderStep.u32 &= ~1u;
            unit->orderStep.u32 &= 0xffffff0fu;
            unit->orderStep.u32 |= 0x10;
        }
        break;
    case 2:
        entry = Entry_Get(unit->coverEntry.s32);
        switch (unit->orderStep.u32 & 0xf0) {
        case 0x10:
            if (Ai_CoverStep(unit, entry, &unit->at228) == 1) {
                unit->orderStep.u32 &= 0xffffff0fu;
                unit->orderStep.u32 |= 0x20;
            }
            break;
        case 0x20:
            Unit_StopAndCrouch(unit);
            break;
        }
        if (((int32_t)g_simTime) >= unit->orderTimer.s32) {
            unit->orderValue.u32 = 0;
            unit->orderTimer.u32 = g_simTime + 0x5a8u;
            unit->orderStep.u32 |= 1;
            unit->orderStep.u32 &= ~2u;
            unit->orderStep.u32 &= 0xffffff0fu;
            unit->orderStep.u32 |= 0x10;
            Unit_StopAndStand(unit);
        }
        break;
    }
    return 0;
}

// FUNCTION: HGSIM 0x100c2279
int __cdecl Ai_StateEscort(UnitPtr unit, short unused)
{
    int result = 0;
    uint16_t partnerKey = unit->partnerKey.u16;
    int16_t key;
    float value;
    UnitPtr partner;
    float dx, dy, dz;
    float sx, sy, sz;
    float px, py, pz;

    (void)unused;
    Unit_SetTargetKey(unit, (short)partnerKey);
    value = Unit_HeadingError(unit);
    Ai_FireTick(unit, W8z_Bits(value));
    if (unit->orderStep.u32 == 1) {
        key = unit->orderKey.s16;
        if ((key & 0x100) != 0) {
            Nav_Remove(unit->number.u32, (uint32_t)(int32_t)key);
            unit->orderKey.u16 = unit->partnerKey.u16;
        }
        partner = PTRTAB((uint32_t)(int32_t)(int16_t)partnerKey & 0xff);
        dx = (float)((double)unit->posX.f32 - (double)partner->posX.f32);
        dy = (float)((double)unit->posY.f32 - (double)partner->posY.f32);
        dz = (float)((double)unit->posZ.f32 - (double)partner->posZ.f32);
        sx = 0.0f;
        sy = Rand_Mod(2) != 0 ? 1.0f : -1.0f;
        sz = 0.0f;
        /* the cross product side x d, rounded to float like the original's three stores */
        px = (float)((double)dz * (double)sy - (double)dy * (double)sz);
        py = (float)((double)dx * (double)sz - (double)dz * (double)sx);
        pz = (float)((double)dy * (double)sx - (double)dx * (double)sy);
        Vec_Normalise(&px, &py, &pz);
        px = (float)((double)px * (double)g_state8000);
        py = (float)((double)py * (double)g_state8000);
        pz = (float)((double)pz * (double)g_state8000);
        px = (float)((double)partner->posX.f32 + (double)px);
        py = (float)((double)partner->posY.f32 + (double)py);
        pz = (float)((double)partner->posZ.f32 + (double)pz);
        key = (int16_t)Nav_Add(unit->number.u32, W8z_Bits(px), W8z_Bits(py), W8z_Bits(pz));
        if (key != -1) {
            Unit_SetTargetStep(unit, (int16_t)((int32_t)key | 0x100));
            unit->orderStep.u32 = 2;
        } else {
            result = -1;
        }
    } else if (unit->orderStep.u32 == 2) {
        if (Unit_ContactTest(unit) == 0) {
            Unit_SetTargetKey(unit, unit->orderKey.s16);
            Ai_HeadingSpeed(unit);
            value = Ai_TurnStep(unit, W8z_Float(0x44fa0000));
            W8z_SetRecordFloat(unit, value);
            if (!(unit->targetRange.f32 > g_state2000))
                unit->orderStep.u32 = 1;
        } else {
            result = -1;
            Nav_Remove(unit->number.u32, unit->orderKey.u16);
            unit->orderKey.u16 = unit->partnerKey.u16;
        }
    } else {
        result = -1;
        Nav_Remove(unit->number.u32, unit->orderKey.u16);
        unit->orderKey.u16 = unit->partnerKey.u16;
    }
    return result;
}

// FUNCTION: HGSIM 0x100c45dc
int __cdecl Ai_CoverStep(UnitPtr unit, void *entry, uint32_t *slot)
{
    int result = 0;
    float value;

    if (Entry_MatchesUnit(entry, unit) == 0)
        return 2;
    Ai_TakeCover(unit, (const void *)entry, slot);
    Unit_SetTargetKey(unit, unit->orderKey.s16);
    if (Unit_ContactTest(unit) == 0) {
        Ai_HeadingSpeed(unit);
        value = Ai_TurnStep(unit, W8z_Float(0x447a0000));
        W8z_SetRecordFloat(unit, value);
    }
    if (!(unit->targetRange.f32 > g_stateThousand)) {
        unit->control->at008.u32 = 0;
        result = 1;
    }
    return result;
}

// FUNCTION: HGSIM 0x100c4e1c
int __cdecl Ai_CoverLook(UnitPtr unit, void *entry, int32_t *slot)
{
    int result;
    int dir = 0;
    int32_t span = 0;
    float value;

    (void)entry;
    Unit_StopAndStand(unit);
    result = Sight_CanSeeTarget(unit, 1);
    Unit_SetTargetKey(unit, unit->partnerKey.s16);
    value = Ai_HeadingSpeed(unit);
    if (result != 0)
        return result;
    if (hg_fabs((double)value) >= (double)g_stateTen)
        return result;
    if (*slot < 0) {
        dir = 0;
        span = (int32_t)(0u - (uint32_t)*slot);
    } else if (*slot > 0) {
        dir = 1;
        span = *slot;
    } else {
        *slot = (int32_t)(g_simTime + 0x16au);
        span = *slot;
        dir = Rand_Mod(2);
        *slot = (int32_t)((uint32_t)*slot * (dir != 0 ? 1u : 0xffffffffu));
    }
    Unit_SetStraffe(unit, dir);
    if (((int32_t)g_simTime) > span) {
        result = 1;
        *slot = 0;
        Unit_SetStraffe(unit, 2);
    } else {
        result = 0;
    }
    return result;
}
