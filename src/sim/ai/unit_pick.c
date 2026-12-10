#include "../data/unitactions.h"
#include "unit_pick.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "fns_1001.h"
#include "hudobj_fill.h"
#include "mission_clear.h"
#include "../gear/anim_is.h"
#include "unit_can.h"
#include "unit_has.h"
#include "image_load.h"
#include "menu_set.h"
#include "image_free.h"
#include "../misc/debug_unit.h"
#include "audio_mission.h"
#include "radio_expire.h"
#include "unit_anim.h"
#include "ai_better.h"
#include "../world/debris_find.h"
#include "../weapon/shot_add.h"
#include "../misc/fns_1004.h"
#include "../files/cache_compare.h"
#include "nav_remove.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "anim_step.h"
#include "group_tick.h"
#include "ai_end.h"
#include "../data/missions.h"
#include "../data/mono.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/actions.h"
#include "actioncalls.h"
#include "../data/records10.h"
#include "ai_reset.h"
#include "group_leader_3.h"
#include "unit_aim.h"
#include "unit_clear_2.h"
#include "unit_find.h"
#include "../gear/gear_is.h"
#include "../misc/actioncalls.h"
#include "../sound/radio_call.h"
#include "../sound/radio_set_2.h"
static const float g_unitKHundred = 100.0f;  /* (was 0x10111108) */


// FUNCTION: HGSIM 0x10011093
void __cdecl Unit_SetupAfterLoad(UnitPtr obj)
{
    uint32_t index;
    UnitPtr player;

    obj->actions = g_actionStates[obj->number.u32];
    obj->lastTick.u32 = 0;
    obj->orderState.u16 = 0;
    obj->navMark.u32 = 0x1000;
    obj->at1c2.u32 = 0;
    obj->at24a = 0;
    obj->at23e.u32 = 0;
    obj->at242.u32 = 0;
    obj->speedScale.f32 = (float)((double)Unit_KindSpeedScale(obj));
    Unit_ResetAi(obj);
    index = (uint32_t)Group_Leader((int)obj->group.u32);
    if (UNIT(index)->driver.u32 == 0 || UNIT(index)->driver.u32 == 1)
        obj->at1b2 = 0;
    else
        obj->at1b2 = 1;
    if (obj->driver.u32 != 2 && obj->driver.u32 != 3)
        return;
    Unit_SetActionSet(obj, 0, 0, (int16_t)Group_Leader((int)obj->group.u32));
    player = PTRTAB(g_playerSelf);
    obj->byte1b6 = obj->at188;
    if (obj->byte1b6 == 0)
        obj->byte1b6 = 1;
    obj->at1d2.u32 = obj->at18a;
    if (obj->at1d2.u32 == 0)
        obj->at1d2.u32 = 0xfa;
    obj->at1ca.u32 = obj->at18c;
    if (obj->at1ca.u32 == 0)
        obj->at1ca.u32 = 0xfa;
    obj->at1ce.u32 = obj->at18e;
    if (obj->at1ce.u32 == 0)
        obj->at1ce.u32 = 0xfa;
    obj->byte1b7 = obj->at190;
    if (obj->byte1b7 == 0)
        obj->byte1b7 = 1;
    obj->at1b8 = obj->at192;
    if ((int8_t)obj->at1b8 == 0)
        obj->at1b8 = 0;
    obj->at1b9 = obj->at194.u8;
    if ((int8_t)obj->at1b9 == 0)
        obj->at1b9 = 5;
    obj->at1ba = obj->at196;
    if (obj->group.u32 == player->group.u32)
        Radio_SetVolume((int)obj->slot.u32, (int)obj->at1ba);
    Ai_SetupStance(obj);
    obj->byte1b6 += 1;
    obj->at1d2.u32 *= 0x64u;
    obj->at1ca.u32 *= 0x64u;
    obj->at1ce.u32 *= 0x64u;
    Ai_Reset(obj);
}

// FUNCTION: HGSIM 0x10011681
void __cdecl Unit_AiTick(UnitPtr obj)
{
    int flag;

    if (!(((s32a)g_simTime) > obj->lastTick.s32))
        return;
    obj->lastTick.u32 = g_simTime;
    if (obj->number.u32 == 0)
        *((u16a *)g_callCounter) = 0;
    if (obj->orderState.s16 == 0xc)
        return;
    /* 1.2 (0x1000a811): its action gate 0x10010cd2 in place of 1.0's early-out Unit_CanJump */
    if (Gear_JetCheck(obj) == 0)
        return;
    if (obj->number.u32 == (uint32_t)Group_Leader((int)obj->group.u32))
        Group_Tick(obj->group.u32);
    if (obj->driver.u32 == 2 || (obj->driver.u32 == 3 && obj->owner.u32 == g_playerSelf)) {
        if (Unit_RunActions(obj) == 0)
            Action_State(ActionStateRt_Of(g_actionRoutines[ACTION_STATE + obj->orderState.s16]), obj, obj->orderKey.u16);
        Unit_SetTargetKey(obj, (short)obj->partnerKey.u16);
        Unit_AimRayIf8(obj);
        return;
    }
    if (obj->gearRec->at4f4 != 0 && obj->at084.s32 != -1 && Unit_SideOf(obj->at084.s32) == 1)
        Unit_SetFlagsNamed((int)obj->number.u32, (PTRTAB(obj->at084.u32))->number.u32);
    if (g_debugExtraShotCheck != 0)
        Ai_MarkWeapons(obj, &flag);
}

// FUNCTION: HGSIM 0x100117f8
int __cdecl Unit_RunActions(UnitPtr obj)
{
    int16_t index = 0;
    int matched = 0;

    Unit_AnswerAttack(obj);
    for (;;) {
        ActionItem *entry = ACTION_LIST(obj)[index];
        int16_t first, second;

        if (entry == 0)
            return 0;
        index = (int16_t)(index + 1);
        first = (int16_t)Action_ResolveKey(AITEM(entry)->key1, obj->partnerKey.u16, 0, obj->orderKey.u16);
        second = (int16_t)Action_ResolveKey(AITEM(entry)->key2, obj->partnerKey.u16, 0, obj->orderKey.u16);
        if (AITEM(entry)->kind == obj->at1a0.s16 && (int32_t)first == (int32_t)obj->at1a2) {
            matched = 1;
            obj->at1a0.u16 = 0;
        }
        if (AITEM(entry)->kind < 8)
            first = (int16_t)Action_Kind(ActionKindRt_Of(g_actionRoutines[ACTION_KIND + AITEM(entry)->kind]), obj, (uint16_t)first, (uint16_t)second);
        if (first != 0 || matched != 0) {
            if (Action_Entry(ActionEntryRt_Of(g_actionRoutines[ACTION_ENTRY + AITEM(entry)->routine]), obj, entry) != 0) {
                int16_t key = (int16_t)Action_ResolveKey(AITEM(entry)->key3, obj->partnerKey.u16, (uint16_t)first, obj->orderKey.u16);

                Unit_StartAction(obj, AITEM(entry)->action, key, 0);
                return 1;
            }
        }
    }
}

// FUNCTION: HGSIM 0x100123bf
void __cdecl Unit_AnswerAttack(UnitPtr obj)
{
    UnitPtr members[8];
    int16_t key;
    int count, i;

    if ((obj->orderFlags.u32 & 1) != 0)
        return;
    key = Unit_FindAttacker(obj);
    if (key == -1)
        return;
    if ((uint32_t)obj->partnerKey.u16 == obj->navMark.u32 && obj->orderState.s16 == 8)
        return;
    if ((obj->orderState.s16 == 2 || obj->orderState.s16 == 3) && (int32_t)obj->partnerKey.u16 == (int32_t)key)
        return;
    if (obj->at1dc != 0) {
        int16_t other, near;
        UnitPtr partner = Unit_PickTargets(obj, key, -3, &other, &near);

        if (partner != 0) {
            if ((partner->orderFlags.u32 & 0x40) != 0)
                key = -1;
            else
                Unit_StartAction(partner, 0, 0, 0);
        }
    }
    if (key == -1)
        return;
    Unit_StartAction(obj, 2, key, 1);
    count = Group_Members((int)obj->group.u32, members, 1);
    for (i = 0; i < count; i++) {
        UnitPtr m = members[i];

        if (m == 0)
            continue;
        if (m->number.u32 == g_playerSelf || m->number.u32 == obj->number.u32)
            continue;
        if (m->orderState.s16 == 2 || m->orderState.s16 == 3)
            continue;
        if ((int32_t)m->partnerKey.u16 == (int32_t)key)
            continue;
        Unit_StartAction(m, 2, key, 1);
    }
}

// FUNCTION: HGSIM 0x1001305e
uint16_t __cdecl Unit_PickNearestByRange(UnitPtr obj, int16_t key, int16_t sel)
{
    int16_t result;

    if (sel != 0)
        return Unit_PickNearestTarget(obj, key, sel);
    result = (int16_t)Unit_PickNearestTarget(obj, key,
                                   (int16_t)Render_Ftol((double)Unit_KeyRange(key) / (double)g_unitKHundred));
    if (result == 0 || (key & 0x100) == 0)
        return (uint16_t)result;
    if ((int32_t)key == obj->navMark.s32)
        Nav_Release(obj);
    if (obj->orderState.s16 != 7) {
        Unit_SetTargetStep(obj, key);
        return (uint16_t)result;
    }
    if ((obj->partnerKey.u16 & 0x400) != 0 || (obj->partnerKey.u16 & 0x100) != 0) {
        Unit_SetTargetStep(obj, key);
        if ((key & 0x100) != 0)
            obj->orderKey.u16 = obj->navSelection.u16;
        else
            obj->orderKey.u16 = obj->selection.u16;
        if ((obj->orderKey.u16 & 0x1000) != 0) {
            Unit_SetTargetStep(obj, 0x100);
            obj->orderKey.u16 = obj->navSelection.u16;
        }
    } else if ((obj->partnerKey.u16 & 0x200) != 0) {
        int32_t i;

        obj->orderKey.u16 = obj->partnerKey.u16;
        Nav_ClearOwn(obj);
        Nav_AddAround(obj);
        obj->orderValue.u32 += 1;
        obj->orderValue.s32 = obj->orderValue.s32 % 4;
        for (i = 0; i < obj->orderValue.s32; i++)
            Unit_SetTargetStep(obj, (int16_t)obj->selection.u16);
    }
    return 0;
}

// FUNCTION: HGSIM 0x10013297
uint16_t __cdecl Unit_PickNearestTarget(UnitPtr obj, int16_t key, int16_t sel)
{
    int16_t result = 0, best = -1, cur = -1;
    int32_t limit = sel == -3 ? 100000000 : (int32_t)sel * 100;
    int32_t dist = limit;

    for (;;) {
        cur = Unit_SelectTarget(obj, key, cur);
        if (cur == -1)
            break;
        if (Group_KeyAllowed(obj->group.u32, (uint16_t)cur, 2) == 0 && Unit_SetTargetKey(obj, cur) != 0 &&
            dist > Render_Ftol(obj->targetRange.f32)) {
            dist = Render_Ftol(obj->targetRange.f32);
            best = cur;
        }
    }
    if (dist < limit && best != -1)
        result = best;
    return (uint16_t)result;
}

// FUNCTION: HGSIM 0x10013372
uint16_t __cdecl Unit_PickFarthestTarget(UnitPtr obj, int16_t key, int16_t sel)
{
    int16_t result = 0, best = -1, cur = -1;
    int32_t limit, dist;

    if (sel == -3)
        limit = 0;
    else if (sel == -4)
        limit = obj->at1d2.s32;
    else if (sel == -2)
        limit = obj->at1ce.s32;
    else if (sel == 0)
        limit = Render_Ftol((double)Unit_KeyRange(key));
    else
        limit = (int32_t)sel * 100;
    dist = limit;
    for (;;) {
        cur = Unit_SelectTarget(obj, key, cur);
        if (cur == -1)
            break;
        if (Group_KeyAllowed(obj->group.u32, (uint16_t)cur, 2) == 0 && Unit_SetTargetKey(obj, cur) != 0 &&
            dist < Render_Ftol(obj->targetRange2.f32)) {
            dist = Render_Ftol(obj->targetRange2.f32);
            best = cur;
        }
    }
    if (dist > limit && best != -1)
        result = best;
    return (uint16_t)result;
}

// FUNCTION: HGSIM 0x100135d4
UnitPtr __cdecl Unit_PickTargets(UnitPtr obj, int16_t key, int16_t sel, int16_t *other, int16_t *near)
{
    UnitPtr members[8];
    UnitPtr found = 0;
    int32_t best = 100000000;
    int16_t cur = -1;
    int count;
    int32_t entry;
    uint16_t kind;

    *near = 0;
    *other = 0;
    count = Group_Members((int)obj->group.u32, members, 1);
    if (count == 0)
        return 0;
    entry = g_missions.currentRow[obj->group.u32];
    if (entry == -1)
        return 0;
    kind = (uint16_t)g_missions.sides[obj->group.u32].rows[entry].type;
    for (;;) {
        int pick;

        cur = Unit_SelectTarget(obj, key, cur);
        if (cur == -1)
            break;
        pick = 0;
        if (Unit_SetTargetKey(obj, cur) == 0)
            continue;
        if (Render_Ftol(obj->targetRange.f32) < best) {
            best = Render_Ftol(obj->targetRange.f32);
            *near = cur;
            pick = 1;
            if ((cur & 0x200) == 0)
                *other = cur;
        }
        if ((cur & 0x200) != 0) {
            int16_t j;

            for (j = 0; j < count; j = (int16_t)(j + 1)) {
                UnitPtr m = members[j];

                if (obj->number.u32 == m->number.u32)
                    continue;
                if ((m->flags.s16 & 0x16) != 0)
                    continue;
                if ((m->partnerKey.u16 & 0xf000) != 0)
                    continue;
                if ((int32_t)m->partnerKey.u16 == (int32_t)cur && (m->orderState.s16 == 3 || m->orderState.s16 == 2) &&
                    pick != 0 && kind != 4) {
                    found = m;
                    pick = 0;
                    break;
                }
            }
            if (pick != 0)
                *other = cur;
        }
    }
    if (*other != 0 && (int16_t)Unit_PickNearestTarget(obj, *other, sel) == 0)
        *other = 0;
    if (*near != 0 && (int16_t)Unit_PickNearestTarget(obj, *near, sel) == 0)
        *near = 0;
    return found;
}

// FUNCTION: HGSIM 0x10013848
uint16_t __cdecl Unit_PickGroupTarget(UnitPtr obj, int16_t key, int16_t sel)
{
    int16_t other, near;

    if ((obj->orderFlags.u32 & 3) != 0)
        return 0;
    if (sel == -2)
        sel = (int16_t)(obj->at1ce.s32 / 100);
    else if (sel == -1)
        sel = (int16_t)(obj->at1ca.s32 / 100);
    else if (sel == 0)
        sel = (int16_t)Render_Ftol((double)Unit_KeyRange(key) / (double)g_unitKHundred);
    Unit_PickTargets(obj, key, sel, &other, &near);
    if (obj->at1dc != 0)
        return (uint16_t)other;
    return (uint16_t)near;
}

// FUNCTION: HGSIM 0x1001457f
void __cdecl Unit_EndAction(UnitPtr obj)
{
    int16_t keep = 0;

    obj->control->at026 = 0;
    obj->control->at028 = 0;
    switch (obj->orderState.s16) {
    case 8: {
        uint32_t group = obj->group.u32;
        const MissionRow *rec = Mission_Row((int32_t)group, g_missions.currentRow[group]);

        if ((int32_t)rec->type == 0x100 && rec->timeLimit > 0 && obj->kind.s32 == 1) {
            obj->control->at056 = 0;
            obj->at224.u32 = 0;
            obj->at228 = 0;
        }
        break;
    }
    case 7:
        if (Group_KeyAllowed(obj->group.u32, obj->partnerKey.u16, 4) != 0 && (obj->orderFlags.u32 & 0x10) != 0)
            Radio_Call(7, (int32_t)obj->slot.u32);
        Nav_ClearOwn(obj);
        break;
    case 5:
        Nav_ClearOwn(obj);
        break;
    case 3:
        Ai_EndOrder(obj);
        obj->control->at00c.u32 = 0;
        obj->control->at000.u32 = 0;
        obj->control->at004.u32 = 0;
        /* fall through: the original continues with the code of state 6 */
    case 6:
        if (Group_KeyAllowed(obj->group.u32, obj->partnerKey.u16, 8) != 0 && (obj->orderFlags.u32 & 0x10) != 0)
            Radio_Call(7, (int32_t)obj->slot.u32);
        break;
    case 2:
        if (Group_KeyAllowed(obj->group.u32, obj->partnerKey.u16, 2) == 0)
            keep = (int16_t)obj->orderFlags.u16;
        else if ((obj->orderFlags.u32 & 0x10) != 0)
            Radio_Call(7, (int32_t)obj->slot.u32);
        break;
    case 13:
        Nav_Remove(obj->number.u32, obj->partnerKey.u16);
        break;
    case 15:
        if ((obj->orderKey.u16 & 0x100) != 0) {
            Nav_Remove(obj->number.u32, obj->orderKey.u16);
            obj->partnerKey.u16 = 0;
            obj->orderKey.u16 = 0;
        }
        obj->at228 = 0;
        break;
    default:
        break;
    }
    obj->orderFlags.u32 &= ~0x10u;
    obj->orderFlags.u32 |= (uint32_t)(int32_t)keep;
}

// FUNCTION: HGSIM 0x10015630
void __cdecl Unit_StartAction(UnitPtr obj, int16_t sel, int16_t key, int flag)
{
    if (sel == -1)
        return;
    if (Unit_HasActionKey(obj, sel) == 0)
        return;
    if (flag != 0)
        Unit_PushOrder(obj, 0);
    else
        Unit_ClearOrders(obj, 0);
    Unit_EndAction(obj);
    if (sel == 5 && key == 0x2201 && obj->number.u32 == (uint32_t)Group_Leader((int)obj->group.u32)) {
        sel = 0;
        key = 0;
    }
    obj->orderKey.u16 = (uint16_t)Unit_ResolveKey(obj, key);
    obj->partnerKey.u16 = obj->orderKey.u16;
    Ai_ExecuteOrder(obj, (uint16_t)sel);
    Unit_RebuildActions(obj);
}

// FUNCTION: HGSIM 0x10015d30
uint16_t __cdecl Group_StartAction(UnitPtr obj, int16_t key, int16_t sel, int16_t other)
{
    int16_t cur = -1;
    int16_t skipped = 0;
    int is4200 = key == 0x4200;
    int allowed = 1;

    for (;;) {
        UnitPtr t;
        int kind4;

        cur = Unit_SelectTarget(obj, key, cur);
        if (cur == -1)
            break;
        if ((cur & 0x200) == 0)
            continue;
        if (other == cur) {
            skipped = (int16_t)(skipped + 1);
            continue;
        }
        t = PTRTAB(cur & 0xff);
        kind4 = t->slot.u32 == 4;
        if (sel == 2 || sel == 5) {
            if (is4200 != 0 && kind4 != 0)
                allowed = 0;
        } else if (kind4 != 0) {
            allowed = 0;
        }
        if (t->number.u32 == g_playerSelf || allowed == 0)
            continue;
        if (t->orderState.s16 == 0xc || Unit_HasActionKey(t, sel) == 0) {
            skipped = (int16_t)(skipped + 1);
            continue;
        }
        if (sel == 3) {
            t->at1b2 = t->at1b2 == 0;
            t->orderFlags.u32 &= ~3u;
            continue;
        }
        t->orderFlags.u32 = 0;
        if (sel == 7)
            Unit_StartAction(t, sel, other, 0);
        else
            Unit_StartAction(t, sel, other, 1);
        if (sel == 2) {
            t->orderFlags.u32 |= 0x11;
        } else {
            if (sel == 5) {
                t->at1b2 = 0;
                t->orderFlags.u32 |= 0x11;
            }
            t->orderFlags.u32 |= 0x12;
        }
    }
    return (uint16_t)skipped;
}
