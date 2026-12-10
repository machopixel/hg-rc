#include "../world/model_point.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../util/access.h"
#include "../data/weapons.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "weapon_slot_2.h"

// FUNCTION: HGSIM 0x1000c6e3
int __cdecl Weapon_SlotKindIs(GearPtr obj, int idx, int val)
{
    WSlotPtr rec;
    const WeaponDef *entry;

    if (obj == 0)
        return 0;
    rec = WSLOT_AT(obj->slots, (uint32_t)idx);
    entry = Weapon_Get((int32_t)(rec->weaponKind.u32));
    return entry->kind.i == val;
}
