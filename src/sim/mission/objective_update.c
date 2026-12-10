#include "objective_update.h"
#include "../util/access.h"
#include "../data/objectives.h"
#include "../data/sim9.h"
#include "../data/state9.h"

// FUNCTION: HGSIM 0x1007c884
void __cdecl Objective_UpdateTime(void)
{
    g_objectiveTime = (uint32_t)(((s32a)g_simTime) / 0xb5);
}
