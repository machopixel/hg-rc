#ifndef HG_SIM_GEAR_GEAR_TICK_H
#define HG_SIM_GEAR_GEAR_TICK_H
#include <stdint.h>
#include "../ai/entry_collect.h"
#include "../util/access.h"

void __cdecl Gear_ResetState(UnitPtr obj);

void __cdecl Gear_TickTimers(GearPtr state);

void __cdecl Gear_TickAi(GearPtr state);

#endif
