#include "../render/render_defs.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../world/model_get.h"
#include "../util/access.h"
#include "../data/weapons.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "weapon_slot.h"

// FUNCTION: HGSIM 0x1000c813
int __cdecl Weapon_SlotIsMissile(const struct GearBlock *obj, int index)
{
    WSlotPtr entry;
    const WeaponDef *record;
    int32_t kind;

    if (obj == 0)
        return 0;
    entry = WSLOT_AT(obj->slots, (uint32_t)index);
    record = Weapon_Get((int32_t)(entry->weaponKind.u32));
    kind = record->kind.i;
    if (kind == 0x3d)
        return 1;
    if (kind > 0x41 && kind <= 0x43)
        return 1;
    return 0;
}
