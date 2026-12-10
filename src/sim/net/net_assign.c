#include "../gear/geartype_value1e.h"
#include "../data/units.h"
#include "../misc/fns_1004.h"
#include "../util/access.h"
#include "../ai/group_pick.h"
#include "../debug/debug_select.h"
#include "../misc/fns.h"
#include "../data/netgame.h"
#include "../data/gear.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../ai/group_leader_3.h"
#include "net_assign.h"
#include "net_object.h"
#include "../mission/mission_reset.h"

// FUNCTION: HGSIM 0x10042a11
void __cdecl Net_AssignOwners(void)
{
    int32_t i, idx;
    UnitPtr rec;

    for (i = 0; i < g_unitCount; i++) {
        rec = PTRTAB(i);
        if (rec->driver.s32 == 3)
            rec->owner.u32 = g_playerSelf;
    }
    Mission_ResetSides();
    for (i = 0; i < g_unitCount; i++) {
        rec = PTRTAB(i);
        idx = Group_Leader(rec->group.s32);
        if (idx == -1) {
            idx = Group_PickLeader(rec->group.s32);
            if (idx == -1)
                idx = ((s32a)g_playerSelf);
        }
        if (UNIT(idx)->driver.s32 != 0 && UNIT(idx)->driver.s32 != 1)
            idx = (int32_t)Net_ObjectOfKey((int16_t)g_netHostKey);
        if (rec->driver.s32 == 3)
            rec->owner.u32 = (uint32_t)idx;
    }
}
