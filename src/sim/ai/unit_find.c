#include "../util/util.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/groups.h"
#include "../data/weapons.h"
#include "../data/world.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "unit_find.h"

// FUNCTION: HGSIM 0x10015c61
int __cdecl Unit_FindBySlot(int value)
{
    UnitPtr current = PTRTAB(g_playerSelf);
    int i;

    if (current == 0)
        return -1;
    for (i = 0; i < g_unitCount; i++) {
        UnitPtr rec = PTRTAB(i);

        if (rec->group.u32 == current->group.u32 && rec->slot.u32 == (uint32_t)value)
            return i;
    }
    return -1;
}

// FUNCTION: HGSIM 0x10016cb7
int __cdecl Group_Members(int index, UnitPtr out[], int flag)
{
    int mask = 6;
    const Group *group = &g_groups[index];
    int n = 0;
    int i;

    if (flag == 0)
        mask |= 0x10;
    for (i = 0; i < group->memberCount; i++) {
        UnitPtr rec = PTRTAB(group->members[i]);

        if ((rec->flags.s16 & mask) == 0)
            out[n++] = rec;
    }
    if (group->hasExtra != 0) {
        UnitPtr rec = PTRTAB(group->members[GROUP_EXTRA_MEMBER]);

        if ((rec->flags.s16 & mask) == 0)
            out[4] = rec;
    }
    return n;
}
