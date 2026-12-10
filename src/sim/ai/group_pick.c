#include "group_pick.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../misc/fns_1004.h"
#include "../gear/group_renumber.h"
#include "group_leader_3.h"
#include "group_renumber.h"
#include "unit_find.h"

// FUNCTION: HGSIM 0x10012843
int __cdecl Group_PickLeader(int index)
{
    UnitPtr list[8];
    int current = Group_Leader(index);
    int found = -1;
    int count = Group_Members(index, list, 1);

    if (count != 0) {
        int i;

        for (i = 0; i < count; i++) {
            UnitPtr rec = list[i];

            if (rec->number.s32 == current)
                continue;
            if ((rec->flags.s16 & 6) == 0) {
                found = rec->number.s32;
                break;
            }
        }
        Group_SetLeader(index, found);
    }
    return found;
}
