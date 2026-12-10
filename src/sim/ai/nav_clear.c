#include "hudobj_fill.h"
#include "../data/units.h"
#include "nav_remove.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/readout.h"
#include "../data/records10.h"

#define TABLE_COUNT ((int32_t)g_nav.count)
#define TABLE_ENTRY(i) ((uint8_t *)&g_nav.points[(uint32_t)(i)])

// FUNCTION: HGSIM 0x1001570f
void __cdecl Nav_ClearOwn(UnitPtr obj)
{
    int i;

    if (TABLE_COUNT == -1)
        return;
    for (i = 0; i < TABLE_COUNT; i++) {
        uint8_t *entry = TABLE_ENTRY(i);

        if ((((const NavPoint *)entry)->flags & 1) == 0)
            continue;
        if (((const NavPoint *)entry)->owner != (obj->number.u32 | 0x200))
            continue;
        if ((obj->navMark.u32 & 0x1000) == 0) {
            if ((obj->navMark.u32 & 0xff) != (uint32_t)i)
                Nav_Remove(obj->number.u32, (uint32_t)i | 0x100);
        } else {
            Nav_Remove(obj->number.u32, (uint32_t)i | 0x100);
        }
    }
}

// FUNCTION: HGSIM 0x10017852
void __cdecl Nav_Release(UnitPtr obj)
{
    if (obj->navMark.u32 != 0)
        return;
    Nav_Remove(obj->number.u32, obj->navMark.u32);
    obj->navMark.u32 = 0x1000;
}
