#include "menu_set.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "hudobj_fill.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../sound/gdi_set.h"
#include "../../platform/music.h"
#include "unit_pick.h"
#include "../debug/unit_handle.h"
#include "gear_apply.h"
#include "../data/readout.h"
#include "../data/settings.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "nav_add.h"

// FUNCTION: HGSIM 0x10012a72
int __cdecl Unit_ResolveKey(UnitPtr obj, int16_t key)
{
    int16_t first, second;

    if (((int)key & 0xf000) == 0)
        return (uint16_t)key;
    Unit_PickTargets(obj, (int16_t)key, -3, &first, &second);    /* 0xfffffffd passed to a 16-bit argument: -3 */
    if (obj->orderState.s16 == 2 && obj->at1dc != 0)
        return (uint16_t)first;
    return second;
}

// FUNCTION: HGSIM 0x10015a63
void __cdecl Nav_AddOwn(UnitPtr obj)
{
    uint32_t a, b, c;
    int index;

    Nav_ClearOwn(obj);
    if (Unit_TargetPoint(obj->number.u32, &a, &c, &b) == 0)
        return;
    index = Nav_Add(obj->number.u32, a, b, c);
    if (index == -1)
        return;
    g_nav.points[(uint32_t)index].flags |= 1;
    g_nav.points[(uint32_t)index].owner = obj->number.u32 | 0x200;
    obj->orderKey.u16 = (uint16_t)((uint32_t)index | 0x100);
}
