/* The action routine numbers. */
#include "actions.h"
#include "../routines.h"
uint32_t g_actionRoutines[0x1e] = {RT_Ai_StopUnit, RT_Ai_SteerTo, RT_Ai_SteerTo, RT_Ai_StopAndAct, RT_Ai_SteerTo, RT_Ai_SteerTo, RT_Ai_SteerTo, RT_Ai_SteerTo, RT_Ai_SteerTo, RT_Ai_SteerTo, RT_Ai_SteerTo, RT_Ai_SteerTo, RT_Ai_StopUnit, RT_Ai_SteerTo, RT_Ai_SteerTo, RT_Ai_SteerTo, 0, RT_Unit_PickNearestTarget, RT_Unit_PickFarthestTarget, RT_Unit_PickNearestByRange, RT_Word_Combine, RT_Word_ClearLow, RT_Group_TryKey, RT_Unit_PickGroupTarget, RT_Action_EntryAlwaysTrue, RT_Unit_ClearOrders, RT_Unit_PushOrder, RT_Unit_PopAction, RT_Group_LeaderPendingOrder, 0};
