/* The gear kinds' routines by name. */
#include "../ai/gearcalls.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../routines.h"
#include "../ai/control_clear.h"
#include "../ai/control_method.h"
#include "../ai/control_reset.h"
#include "../gear/gear_destroyed.h"
#include "../gear/gear_method.h"
#include "../gear/gear_reset.h"
#include "../gear/gear_state.h"
#include "../gear/gear_tick.h"
#include "gearcalls.h"

int __cdecl Gear_AllocControl(uint32_t unused, UnitPtr owner);
void __cdecl Gear_Reset(UnitPtr obj);
void __cdecl Unit_MoveFrame(GearPtr rec);
void __cdecl Gear_FrameUpdate(GearPtr rec);
void __cdecl Gear_StateTick(GearPtr obj);
void __cdecl Cockpit_UpdateIf(GearPtr p);
void __cdecl Gear_Destroyed(GearPtr p);
int __cdecl Gear_AllocControlHeaders(uint32_t unused, UnitPtr owner);
void __cdecl Control_Clear(UnitPtr obj);
void __cdecl Control_Reset(GearPtr obj);
void __cdecl Control_Step(GearPtr ctl);
void __cdecl Control_MethodNone(void);
int __cdecl Gear_AllocRecord(uint32_t unused, UnitPtr owner);
void __cdecl Gear_ResetState(UnitPtr obj);
void __cdecl Gear_TickTimers(GearPtr state);
void __cdecl Gear_TickAi(GearPtr state);
void __cdecl Gear_MethodNone(void);


void __cdecl Gear_Init(GearInitRt routine, int index, UnitPtr gear)
{
    switch (routine.id) {
    case RT_Gear_AllocControl:
        Gear_AllocControl((uint32_t)index, gear);
        break;
    case RT_Gear_AllocControlHeaders:
        Gear_AllocControlHeaders((uint32_t)index, gear);
        break;
    case RT_Gear_AllocRecord:
        Gear_AllocRecord((uint32_t)index, gear);
        break;
    }
}

void __cdecl Gear_Method(GearMethodRt routine, void *arg)
{
    switch (routine.id) {
    case RT_Gear_Reset:
        Gear_Reset((UnitPtr)(uintptr_t)arg);           /* the at030 methods get the unit (Gear_RunMethods) */
        break;
    case RT_Unit_MoveFrame:
        Unit_MoveFrame(GPTR(arg));
        break;
    case RT_Gear_FrameUpdate:
        Gear_FrameUpdate(GPTR(arg));
        break;
    case RT_Gear_StateTick:
        Gear_StateTick(GPTR(arg));
        break;
    case RT_Cockpit_UpdateIf:
        Cockpit_UpdateIf(GPTR(arg));
        break;
    case RT_Gear_Destroyed:
        Gear_Destroyed(GPTR(arg));
        break;
    case RT_Control_Clear:
        Control_Clear(UPTR(arg));          /* Control_Clear takes the unit */
        break;
    case RT_Control_Reset:
        Control_Reset(GPTR(arg));
        break;
    case RT_Control_Step:
        Control_Step(GPTR(arg));
        break;
    case RT_Control_MethodNone:
        Control_MethodNone();
        break;
    case RT_Gear_ResetState:
        Gear_ResetState((UnitPtr)(uintptr_t)arg);
        break;
    case RT_Gear_TickTimers:
        Gear_TickTimers(GPTR(arg));
        break;
    case RT_Gear_TickAi:
        Gear_TickAi(GPTR(arg));
        break;
    case RT_Gear_MethodNone:
        Gear_MethodNone();
        break;
    }
}
