#include "weapon_set.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../fx/data_unscramble.h"
#include "../data/keys.h"
#include "../data/menu.h"
#include "../data/renderstate.h"
#include "../data/hud9.h"
#include "../data/records10.h"


// FUNCTION: HGSIM 0x100d635e
void __cdecl Weapon_SetGroup(GearPtr obj, int index, int value)
{
    if (value >= 0 && value < 3) {
        WSlotPtr entry = WSLOT_AT(obj->slots, (uint32_t)index);

        entry->group.u32 = (uint32_t)value;
    }
}

// FUNCTION: HGSIM 0x100d67af
void __cdecl Weapon_ToggleLink(GearPtr obj)
{
    int32_t index;
    int32_t value;

    obj->stateFlags = (uint16_t)(obj->stateFlags ^ 0x4000);
    index = (int32_t)obj->selectedSlot.u32;
    value = (int32_t)(WSLOT_AT(obj->slots, (uint32_t)index))->group.u32;
    index = index + 1;
    if ((WSLOT_AT(obj->slots, (uint32_t)index))->inUse.u32 == 0xFFFFFFFFu)
        index = 0;
    Weapon_SetGroup(obj, index, value);
}
