#include "../mission/weapon_selected.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../util/access.h"
#include "../data/weapons.h"
#include "weapon_selected.h"

// FUNCTION: HGSIM 0x100d624d
int __cdecl Weapon_SelectedAmmo(GearPtr obj)
{
    WSlotPtr e;

    if (obj->selectedSlot.s32 == -1)
        return 0;
    e = WSLOT_AT(obj->slots, (uint32_t)obj->selectedSlot.s32);
    if (Weapon_Get((int32_t)(e->weaponKind.u32))->ammoScale.i > 0 && e->at020.s32 > 0) {
        e->at020.s32 = 0;
        e->state.s32 = -1;
        return 1;
    }
    return 0;
}
