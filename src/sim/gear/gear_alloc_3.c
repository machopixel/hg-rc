#include "screen_alloc.h"
#include "../data/gearparts.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/gearalloc.h"
#include "../crt/heap_alloc.h"
#include "heap_alloc.h"
#include "../view/view.h"
#include "../util/util.h"
#include "../render/light_set_2.h"
#include "camera_set.h"
#include "../ai/weapon_select_2.h"
#include "gearword_low.h"
#include "../world/str_compare.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/view9.h"
#include "../crt/heap_alloc_3.h"
#include "gear_control.h"


// FUNCTION: HGSIM 0x1003730b
int __cdecl Gear_AllocRecord(uint32_t unused, UnitPtr owner)
{
    GearPtr rec;
    GearAlloc *all;
    WSlotPtr entry;
    int i;

    (void)unused;
    owner->gearRec = 0;
    rec = Heap_AllocRaw((uint32_t)Gear_ControlSize());
    if (rec == 0)
        return 0;
    all = (GearAlloc *)(void *)rec;   /* the weapon slots, parts and links after the gear block */
    rec->slots = WPTR(all->slots);
    rec->parts = PPTR(all->parts);
    rec->links = LPTR(all->links);
    rec->unit = owner;
    for (i = 0; i < 10; i++)
        rec->mountNodes[i] = 0;
    owner->gearRec = GPTR(rec);
    owner->at02c = (uint32_t)sizeof(GearBlock);   /* 1.2: 0xc51 */
    entry = rec->slots;
    for (i = 0; i < 8; i++) {
        entry->inUse.u32 = 0xffffffffu;
        entry->weaponKind.u32 = 0xffffffffu;
        entry->state.u32 = 0xffffffffu;
        entry->at010.u32 = 0;
        entry->at014 = 0;
        entry->at020.u32 = 0xffffffffu;
        entry = WSLOT_AT(entry, 1);
    }
    return 1;
}
