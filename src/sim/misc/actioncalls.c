/* The action routines by name (data/actions.h): a routine number from g_actionRoutines calls its routine. A number
   of 0 (no routine) calls nothing; the original calls address 0. */
#include "../ai/actioncalls.h"
#include "../util/access.h"
#include "../routines.h"
#include "../ai/ai_steer.h"
#include "../ai/mission_clear.h"
#include "../gear/anim_is.h"
#include "../ai/unit_can.h"
#include "../files/table_find.h"
#include "group_for.h"
#include "../sound/menu_set.h"
#include "debug_unit.h"
#include "../ai/unit_pick.h"
#include "../debug/debug_slot.h"
#include "../ai/group_try.h"
#include "../ai/unit_aim.h"
#include "../ai/unit_clear_2.h"
#include "../ai/unit_pop.h"
#include "../ai/unit_set_7.h"
#include "actioncalls.h"
#include "../util/table_find.h"
#include "../util/word_clear.h"

void __cdecl Action_State(ActionStateRt routine, UnitPtr obj, uint32_t action)
{
    switch (routine.id) {
    case RT_Ai_StopUnit:
        Ai_StopUnit(obj, (int16_t)action);
        return;
    case RT_Ai_SteerTo:
        Ai_SteerTo(obj, (int16_t)action);
        return;
    case RT_Ai_StopAndAct:
        Ai_StopAndAct(obj, (int16_t)action);
        return;
    }
}

uint32_t __cdecl Action_Kind(ActionKindRt routine, UnitPtr obj, uint32_t key, uint32_t sel)
{
    switch (routine.id) {
    case RT_Word_Combine:
        return (uint32_t)Word_Combine(obj, (uint16_t)key, (uint16_t)sel);
    case RT_Word_ClearLow:
        return (uint32_t)Word_ClearLow(obj, (uint16_t)key, (uint16_t)sel);
    case RT_Unit_PickNearestByRange:
        return (uint32_t)Unit_PickNearestByRange(obj, (int16_t)key, (int16_t)sel);
    case RT_Unit_PickNearestTarget:
        return (uint32_t)Unit_PickNearestTarget(obj, (int16_t)key, (int16_t)sel);
    case RT_Unit_PickFarthestTarget:
        return (uint32_t)Unit_PickFarthestTarget(obj, (int16_t)key, (int16_t)sel);
    case RT_Unit_PickGroupTarget:
        return (uint32_t)Unit_PickGroupTarget(obj, (int16_t)key, (int16_t)sel);
    case RT_Group_TryKey:
        return (uint32_t)Group_TryKey(obj, (uint16_t)key, (uint16_t)sel);
    }
    return 0;
}

int __cdecl Action_Entry(ActionEntryRt routine, UnitPtr obj, void *entry)
{
    switch (routine.id) {
    case RT_Action_EntryAlwaysTrue:
        return (int)Action_EntryAlwaysTrue(obj, entry);
    case RT_Unit_ClearOrders:
        return (int)Unit_ClearOrders(obj, entry);
    case RT_Unit_PushOrder:
        return (int)Unit_PushOrder(obj, entry);
    case RT_Unit_PopAction:
        return (int)Unit_PopAction(obj, entry);
    case RT_Group_LeaderPendingOrder:
        return (int)Group_LeaderPendingOrder(obj, (void *)entry);
    }
    return 0;
}
