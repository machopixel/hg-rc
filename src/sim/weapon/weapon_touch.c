#include "../input/weapon_touch.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/game9.h"
#include "weapon_touch.h"

// FUNCTION: HGSIM 0x10019670
void __cdecl Weapon_TouchSlots(void)
{
    GearPtr gear = UNIT(((s32a)g_playerSelf))->gearRec;
    int i;

    for (i = 0; i < 8; i++) {
        WSlotPtr record = WSLOT_AT(gear->slots, (uint32_t)i);

        (void)*(volatile u32a *)BYTES(WADDR(record, weaponKind));
    }
}
