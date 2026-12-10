#include "group_place.h"
#include "../data/units.h"
#include "gear_apply.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "../world/str_compare.h"
#include "../data/groups.h"
#include "../data/sim9.h"
#include "../crt/str_compare.h"

// FUNCTION: HGSIM 0x100527fa
int __cdecl Group_PlaceLeader(int index, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    int result = 0;
    int32_t idx = 0; /* the original leaves this unset when index >= 16 */
    uint32_t i, x, y, z;
    UnitPtr rec;

    if (index < 0x10) {
        idx = g_groups[index].leader;
        if ((uint32_t)idx < ((u32a)g_unitCount)) {
            rec = PTRTAB(idx);
            rec->posX.u32 = a;
            rec->posY.u32 = b;
            rec->posZ.u32 = c;
            rec->heading.u32 = d;
            Node_SetLocalPosition(rec->node, a, b, c);
            Node_SetRotation(rec->node, 0, d, 0, 0);
            Node_Update(rec->node);
            for (i = 0; i < ((u32a)g_unitCount); i++) {
                rec = PTRTAB(i);
                if (rec->group.s32 != index)
                    continue;
                Unit_TargetPoint(i, &x, &y, &z);
                Node_SetLocalPosition(rec->node, x, b, y);
                Node_SetRotation(rec->node, 0, z, 0, 0);
                Node_Update(rec->node);
                rec->posX.u32 = x;
                rec->posY.u32 = b;
                rec->posZ.u32 = y;
                rec->heading.u32 = z;
            }
            result = 1;
        }
    }
    Mem_Move(g_groups[index].matrix, Node_WorldMatrix(UNIT(idx)->node), sizeof(g_groups[index].matrix));
    return result;
}
