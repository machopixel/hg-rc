#include <stdint.h>
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../util/x87_less.h"
#include "../data/states.h"
#include "../data/weapons.h"
#include "weapon_range_2.h"

// FUNCTION: HGSIM 0x100c05cb
float __cdecl Weapon_RangeOf(UnitPtr obj)
{
    float result = 5000.0f; /* dword 0x459c4000 */

    if (obj != 0) {
        GearPtr block = obj->gearRec;

        if (block->selectedSlot.s32 != -1) {
            WSlotPtr rec = WSLOT_AT(block->slots, (uint32_t)block->selectedSlot.s32);
            const WeaponDef *t = Weapon_Get((int32_t)(rec->weaponKind.u32));

            result = (float)(((double)t->range.f + (double)t->value4c.f) * (double)g_stateHalf);
        }
    }
    return result;
}
