/* The gear kinds. */
#include "gearkinds.h"
#include "../routines.h"
GearKind g_gearKinds[11] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
    {1, RT_Gear_AllocControl, RT_Gear_Reset, RT_Unit_MoveFrame, RT_Gear_FrameUpdate, RT_Gear_StateTick, RT_Cockpit_UpdateIf, RT_Gear_Destroyed},
    {2, RT_Gear_AllocControl, RT_Gear_Reset, RT_Unit_MoveFrame, RT_Gear_FrameUpdate, RT_Gear_StateTick, RT_Cockpit_UpdateIf, RT_Gear_Destroyed},
    {3, RT_Gear_AllocControlHeaders, RT_Control_Clear, RT_Control_Reset, RT_Control_Step, 0, 0, RT_Control_MethodNone},
    {4, RT_Gear_AllocControl, RT_Gear_Reset, RT_Unit_MoveFrame, RT_Gear_FrameUpdate, RT_Gear_StateTick, RT_Cockpit_UpdateIf, RT_Gear_Destroyed},
    {5, RT_Gear_AllocControl, RT_Gear_Reset, RT_Unit_MoveFrame, RT_Gear_FrameUpdate, RT_Gear_StateTick, RT_Cockpit_UpdateIf, RT_Gear_Destroyed},
    {6, RT_Gear_AllocControl, RT_Gear_Reset, RT_Unit_MoveFrame, RT_Gear_FrameUpdate, RT_Gear_StateTick, RT_Cockpit_UpdateIf, RT_Gear_Destroyed},
    {7, RT_Gear_AllocRecord, RT_Gear_ResetState, RT_Gear_TickTimers, RT_Gear_TickAi, 0, 0, RT_Gear_MethodNone},
    {8, RT_Gear_AllocControl, RT_Gear_Reset, RT_Unit_MoveFrame, RT_Gear_FrameUpdate, RT_Gear_StateTick, RT_Cockpit_UpdateIf, RT_Gear_Destroyed},
    {9, RT_Gear_AllocControl, RT_Gear_Reset, RT_Unit_MoveFrame, RT_Gear_FrameUpdate, RT_Gear_StateTick, RT_Cockpit_UpdateIf, RT_Gear_Destroyed},
    {10, RT_Gear_AllocControl, RT_Gear_Reset, RT_Unit_MoveFrame, RT_Gear_FrameUpdate, RT_Gear_StateTick, RT_Cockpit_UpdateIf, RT_Gear_Destroyed}
};
