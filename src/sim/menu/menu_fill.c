#include "../debug/model_add.h"
#include "../data/menus.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../debug/debug_fix.h"
#include "../data/sim9.h"
#include "../ai/group_leader_2.h"
#include "../ai/unit_find.h"
#include "menu_fill.h"
#include "../ai/unit_slot.h"

/* One item copied whole (the original: five dwords by rep movsd); the two are different items or the same one. */
static void CopyEntry(MenuItem *dst, const MenuItem *src)
{
    *dst = *src;
}

/* item index of the menu (its MenuItems follow the 0x18-byte Menu) */
#define Entry(obj, index) (&MENU_ITEMS(obj)[(index)])

// FUNCTION: HGSIM 0x1000ff5b
int __cdecl Menu_FillSlotEntry(const void *unused, void *obj)
{
    Menu *o = (Menu *)obj;
    int32_t slot, last;

    if (obj == 0)
        return 0;
    slot = (int32_t)o->word08;
    if ((int32_t)(Group_LeaderCount() - 1) == 0) {
        CopyEntry(Entry(o, 0), Entry(o, 8));
        CopyEntry(Entry(o, 1), Entry(o, 7));
        o->count.s32 = 2;
        return 1;
    }
    if (Unit_SlotUsable(slot) == 0) {
        last = o->count.s32;
        CopyEntry(Entry(o, 0), Entry(o, last));
        last = o->count.s32 - 1;
        CopyEntry(Entry(o, 1), Entry(o, last));
        o->count.s32 = 2;
    }
    return 1;
}
