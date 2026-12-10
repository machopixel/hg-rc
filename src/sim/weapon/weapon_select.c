#include "../ai/weapon_select.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../util/access.h"
#include "../data/weapons.h"
#include "../data/records10.h"
#include "weapon_select.h"

// FUNCTION: HGSIM 0x100d60b6
int __cdecl Weapon_SelectGroup(GearPtr obj, int v)
{
    int found = 0;
    int32_t i;

    if (v < 0 || v >= 3)
        return 0;
    if (obj->slotCount.s32 <= 0)
        return 0;
    if (v == (WSLOT_AT(obj->slots, (uint32_t)obj->selectedSlot.s32))->group.s32)
        return 1;
    for (i = 0; i < 8 && !found; i++) {
        WSlotPtr rec = WSLOT_AT(obj->slots, (uint32_t)i);
        int32_t kind = rec->weaponKind.s32;
        const WeaponDef *entry;

        if (kind < 0)
            continue;
        entry = Weapon_Get((int32_t)(kind));
        if (rec->inUse.s32 != -1 && rec->group.s32 == v && rec->state.s32 != -1 && (entry->flags.u & 4) != 0) {
            found = 1;
            obj->selectedSlot.s32 = i;
        }
    }
    return found;
}

// FUNCTION: HGSIM 0x100d6200
int __cdecl Weapon_SelectedReady(GearPtr obj)
{
    int r = -1;

    if (obj->selectedSlot.s32 != -1)
        r = (WSLOT_AT(obj->slots, (uint32_t)obj->selectedSlot.s32))->state.s32 == 1;
    return r;
}
