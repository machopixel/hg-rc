#include "ai_order.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../util/util.h"
#include "hudobj_fill.h"
#include "audio_mission.h"
#include "ai_start.h"
#include "../hud/ai_choose.h"
#include "ai_end.h"
#include "hud_draw.h"
#include "unit_can_2.h"
#include "ai_aim.h"
#include "ai_set.h"
#include "ai_aim_2.h"
#include "ai_turn.h"
#include "ai_entry.h"
#include "ai_state.h"
#include "ai_state_2.h"
#include "../hud/hud_list.h"
#include "../data/orders.h"
#include "../data/sim9.h"
#include "ai_choose.h"
#include "../misc/misc_misc_100c.h"

/* The answer of a step that reports 1 (done), -1 (failed) or 0 (going on) into the result word +0x22c. */
static int W13_Result(UnitPtr unit, int r)
{
    if (r == -1) {
        unit->at22c.u16 = 0xffff;
        return 1;
    }
    if (r == 1) {
        unit->at22c.u16 = 1;
        return 1;
    }
    unit->at22c.u16 = 0;
    return 0;
}

/* As W13_Result for steps 22 / 23: 1 also copies the entry +0x23a to +0x22e; any other non-zero answer fails. */
static int W13_EntryResult(UnitPtr unit, int r)
{
    if (r == 0)
        return 0;
    if (r == 1) {
        unit->at22c.u16 = 1;
        unit->at22e = unit->coverEntry.u32;
    } else {
        unit->at22c.u16 = 0xffff;
    }
    return 1;
}

/* Step 1: move to the formation slot +0x218 of the leader (unit table entry of the word +0x1aa). */
static int W13_SlotMove(UnitPtr unit, int16_t key)
{
    UnitPtr lead;

    if (unit->orderTimer.s32 > ((s32a)g_simTime))
        return 1;
    Nav_ClearOwn(unit);
    if (Unit_SetTargetKey(unit, unit->partnerKey.s16) != 1)
        return 1;
    lead = PTRTAB(unit->partnerKey.u16 & 0xff);
    if (unit->orderStep.s32 != 0)
        lead->at270[unit->orderStep.s32 / 2] -= 1;
    unit->orderTimer.u32 = g_simTime + 0x21fu;
    if (unit->orderValue.s32 == -1) {
        unit->orderStep.s32 = Ai_ChooseSide(unit);
        unit->orderValue.u32 = 0;
    }
    Nav_Reach(unit, unit->partnerKey.u16, unit->orderStep.s16, 0x466a6000u); /* 15000.0f */
    lead->at270[unit->orderStep.s32 / 2] += 1;
    Ai_StateHold(unit, key);
    return 0;
}

// FUNCTION: HGSIM 0x100be0f0
void __cdecl Ai_OrderStep(UnitPtr unit, int16_t key)
{
    int done = 0;
    GearPtr rec = unit->gearRec;
    int16_t state;

    g_aiOrderSteps.byRecord = 0;
    g_aiOrderSteps.byTime = 0;
    g_aiOrderSteps.byManeuver = 0;
    if (unit->aiOrder.s16 == -1) {
        unit->aiOrder.u16 = (uint16_t)Ai_ChooseOrder(unit);
        if (unit->aiOrder.s16 != -1)
            Ai_StartOrder(unit);
        return;
    }
    switch (unit->aiOrder.s16) {
    case 0:
        Unit_FallCheck(unit);
        Ai_MoveToRange(unit, key);
        break;
    case 1:
        done = W13_SlotMove(unit, key);
        break;
    case 2:
        Unit_FallCheck(unit);
        done = Ai_StateApproach(unit, key) != 0;
        break;
    case 3:
        Unit_FallCheck(unit);
        done = Ai_StateApproach(unit, key) != 0;
        if (Unit_ContactTest(unit) == 0)
            unit->control->at00c.f32 =
                (float)((double)(int32_t)(unit->orderStep.u32 * 0x1c2u) + (double)unit->control->at00c.f32);
        if (unit->orderTimer.s32 <= ((s32a)g_simTime)) {
            unit->orderStep.u32 = 0u - unit->orderStep.u32;
            unit->orderTimer.u32 = g_simTime + 0x21fu;
        }
        break;
    case 4:
        done = Ai_StateCloseIn(unit, key) != 0;
        break;
    case 5:
        if (Ai_StateEngage(unit, key) != 0 || unit->gearRec->at510.s32 <= 0)
            done = 1;
        break;
    case 6:
        done = Ai_StateFollow(unit, key) != 0;
        break;
    case 7:
        Unit_FallCheck(unit);
        done = Ai_StateGuard(unit, key) != 0;
        break;
    case 8:
        Unit_FallCheck(unit);
        done = Ai_TurnFireStop(unit, key) != 0;
        break;
    case 9:
        done = Ai_StateAttack(unit, key) != 0;
        break;
    case 10:
        Ai_TurnFireContact(unit, key);
        break;
    case 11:
        done = Ai_AimAndFire(unit, key) != 0;
        break;
    case 12:
        Unit_FallCheck(unit);
        done = Ai_StatePatrol(unit, key) != 0;
        break;
    case 13:
        Ai_StateWaypoint(unit, key);
        break;
    case 14: {
        int r = Ai_StatePickEntry(unit);

        if (r == -1) {
            unit->at22c.u16 = 0xffff;
            unit->at22e = 0xffffffffu;
            unit->coverEntry.u32 = 0xffffffffu;
            done = 1;
        } else if (r == 1) {
            unit->at22c.u16 = 1;
            unit->at22e = unit->coverEntry.u32;
            done = 1;
        } else {
            unit->at22c.u16 = 0;
        }
        unit->aiNext.s32 = Ai_NoOrder();
        break;
    }
    case 16:
        done = W13_Result(unit, Ai_TurnAndStop(unit));
        break;
    case 17:
        done = W13_Result(unit, Ai_StateCover(unit));
        break;
    case 19:
        done = Ai_StateEscort(unit, key) != 0;
        break;
    case 20:
        done = Ai_StateBackOff(unit, key) != 0;
        break;
    case 21:
        done = Ai_StateCrouch(unit, key) != 0;
        break;
    case 22:
        done = W13_EntryResult(unit, Ai_StateSearchNear(unit, key));
        break;
    case 23:
        done = W13_EntryResult(unit, Ai_StateSearchFar(unit, key));
        break;
    case 24:
        Ai_AimAtKey(unit);
        break;
    case 25:
        Ai_TurnAndFire(unit);
        break;
    case 26:
        done = Ai_TurnFireApproach(unit);
        break;
    case 27:
        Ai_StanceStep(unit);
        break;
    default:
        break;
    }
    if (unit->kind.s32 == 1 && Unit_CanAct(rec) != 0) {
        g_aiOrderSteps.byRecord = 1;
        done = 1;
    }
    if (unit->orderTime.s32 != 0 && unit->orderTime.s32 <= ((s32a)g_simTime)) {
        g_aiOrderSteps.byTime = 1;
        done = 1;
    }
    if (unit->aiNext.s32 != -1) {
        g_aiOrderSteps.byManeuver = 1;
        done = 1;
    } else if (unit->kind.s32 == 1 && Rand_Mod(0x61) < 3) {
        state = unit->aiOrder.s16;
        if (state != 0x18 && state != 0x19 && state != 0 && state != 0x10 && state != 0x11 && state != 0x1a &&
            state != 0x1b) {
            int32_t pick;

            done = 1;
            pick = Rand_Mod(0x40) >> 4;
            g_aiOrderSteps.maneuverPick = (uint32_t)pick;
            unit->aiNext.s32 = g_aiManeuverPicks[pick];
        }
    }
    if (done)
        Ai_EndOrder(unit);
}
