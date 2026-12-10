#include "../debug/debug_fix.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../debug/model_add.h"
#include "../data/missions.h"
#include "../data/groups.h"
#include "../data/hud.h"
#include "../data/game9.h"
#include "group_leader_2.h"

// FUNCTION: HGSIM 0x10017892
uint32_t __cdecl Group_LeaderCount(void)
{
    UnitPtr record = PTRTAB(g_playerSelf);

    return (uint32_t)g_groups[record->group.u32].memberCount;
}
