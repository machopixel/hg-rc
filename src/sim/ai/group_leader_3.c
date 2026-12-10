#include "../misc/fns_1004.h"
#include "../data/targetrecord.h"
#include "../data/units.h"
#include "../data/groups.h"
#include "../data/gear.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "group_leader_3.h"

// FUNCTION: HGSIM 0x10052aaf
int __cdecl Group_Leader(int index)
{
    int value = 0;

    if (index < 0x10)
        value = g_groups[index].leader;
    return value;
}

// FUNCTION: HGSIM 0x10052be7
int __cdecl Unit_SideOf(int index)
{
    UnitPtr record = PTRTAB((uint32_t)index);

    return (int)g_groups[record->group.u32].notLocal;
}

// FUNCTION: HGSIM 0x10052c02
int __cdecl Target_SideOf(int index)
{
    int entry = (int)TGT_AT(index)->order;

    if (entry < 0)
        return 2;
    return ((int *)g_groupBook.words)[entry];
}
