#include "../gear/group_renumber.h"
#include "../data/formation.h"
#include "../data/units.h"
#include "ai_fp.h"
#include "group_pick.h"
#include "../misc/fns_1004.h"
#include "../data/groups.h"
#include "../data/sim9.h"
#include "../data/records10.h"
#include "group_leader_3.h"
#include "group_renumber.h"

// FUNCTION: HGSIM 0x100526e3
int __cdecl Group_SetLeader(int index, int val)
{
    int result = 0;
    Group *group = &g_groups[index];

    if (val == -1) {
        group->leader = -1;
    } else if (val < g_unitCount && index < 0x10) {
        UnitPtr rec = PTRTAB(val);
        float a = FORMATION(index)->x[rec->slot.u32].f32;
        float b = FORMATION(index)->z[rec->slot.u32].f32;
        uint16_t i;

        group->leader = val;
        for (i = 0; i < 8; i++) {
            FORMATION(index)->x[i].f32 = (float)((double)FORMATION(index)->x[i].f32 - (double)a);
            FORMATION(index)->z[i].f32 = (float)((double)FORMATION(index)->z[i].f32 - (double)b);
        }
        result = 1;
    }
    return result;
}

// FUNCTION: HGSIM 0x10052ad6
int __cdecl Group_Renumber(int index)
{
    Group *group = &g_groups[index];
    int16_t current = (int16_t)Group_Leader(index);
    int16_t i;
    int16_t number;

    if (current == -1) {
        current = (int16_t)Group_PickLeader(index);
        if (current == -1)
            return 0;
    }
    number = 1;
    for (i = 0; i < group->memberCount; i++) {
        UnitPtr rec = PTRTAB(group->members[i]);

        if (rec->kind.s32 == 1 && (rec->flags.s16 & 6) == 0) {
            if (rec->number.s32 == (int)current) {
                rec->slot.u32 = 0;
            } else {
                rec->slot.u32 = (uint32_t)(int)number;
                number = (int16_t)(number + 1);
            }
        }
    }
    if (group->hasExtra != 0) {
        UnitPtr rec = PTRTAB(group->members[GROUP_EXTRA_MEMBER]);

        if ((rec->flags.s16 & 6) == 0)
            rec->slot.u32 = 4;
    }
    return 1;
}
