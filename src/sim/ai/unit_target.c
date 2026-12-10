#include "gear_apply.h"
#include "../data/formation.h"
#include "../data/units.h"
#include "../input/input_set.h"
#include "../misc/fns_1004.h"
#include "../world/node_world.h"
#include "../view/mat3x4_invert.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../input/input_add.h"
#include "../data/world.h"
#include "../data/texts.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "group_leader_3.h"

// FUNCTION: HGSIM 0x100529a2
int __cdecl Unit_TargetPoint(uint32_t index, uint32_t *x, uint32_t *y, uint32_t *z)
{
    uint32_t zero = 0;
    uint32_t group, other, column;

    if (index >= ((u32a)g_unitCount))
        return 0;
    group = (PTRTAB(index))->group.u32;
    other = (uint32_t)Group_Leader((int)group);
    column = UNIT(index)->slot.u32;
    if (other != index) {
        *(u32a *)x = FORMATION(group)->x[column].u32;
        *(u32a *)y = FORMATION(group)->z[column].u32;
        *(u32a *)z = FORMATION(group)->heading[column].u32;
        Mat3x4_TransformPoint(Node_WorldMatrix(UNIT(other)->node), (float *)x, (float *)&zero,
                              (float *)y);
    } else {
        *(u32a *)x = UNIT(other)->posX.u32;
        *(u32a *)y = UNIT(other)->posZ.u32;
        *(u32a *)z = UNIT(other)->heading.u32;
    }
    return 1;
}
