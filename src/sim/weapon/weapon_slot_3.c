#include "../util/util.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/groups.h"
#include "../data/weapons.h"
#include "../data/world.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "weapon_slot_3.h"

// FUNCTION: HGSIM 0x1000c749
int __cdecl Weapon_SlotHasFlags(GearPtr obj, int index, unsigned mask)
{
    int result = 0;

    if (obj != 0) {
        WSlotPtr entry = WSLOT_AT(obj->slots, (uint32_t)index);
        const WeaponDef *rec = Weapon_Get((int32_t)(entry->weaponKind.u32));

        if ((rec->flags86.u & mask) != 0)
            result = 1;
    }
    return result;
}

// FUNCTION: HGSIM 0x100c3668
int __cdecl Weapon_AnyReady(GearPtr obj)
{
    int found = 0;

    if (obj != 0) {
        short i;

        for (i = 0; i < obj->slotCount.s32 && !found; i++) {
            WSlotPtr entry = WSLOT_AT(obj->slots, (uint32_t)(int)i);

            if (entry->state.s32 != -1 && entry->at020.u32 != 0)
                found = 1;
        }
    }
    return !found && obj->slotCount.s32 != 0;
}
