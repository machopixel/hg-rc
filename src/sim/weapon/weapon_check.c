#include "weapon_check.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../ai/weapon_select_2.h"
#include "../util/access.h"
#include "../ai/ai_state_2.h"
#include "../data/weapons.h"
#include "weapon_select_2.h"

#define W7Q_RECORD(block, i) (WSLOT_AT((block)->slots, (uint32_t)(i)))

/* The set-up of one record in state 1 (the common body of Weapon_ForEachSelected and Weapon_CheckLocks). */
static void W7q_SetUpRecord(GearPtr block, WSlotPtr rec, const WeaponDef *type)
{
    if (type->kind.i == 0x3d && rec->at020.s32 != -2)
        block->flags = (uint16_t)(block->flags | 0x800u);
    else
        rec->state.u32 = 2;
    rec->at02c.u32 = type->ammoScale.u;
    rec->at010.u32 = 0;
    Ai_AimWeapon(rec, block);
    if ((type->flags86.u & 1u) != 0 && (block->stateFlags & 0x80u) != 0) {
        rec->at018 = (block->unit)->selection.u32 & 0xffu;
        rec->at01c = (block->unit)->selection.u32 & 0xf00u;
    } else {
        rec->at01c = 0;
        rec->at018 = 0;
    }
}

// FUNCTION: HGSIM 0x100d650f
void __cdecl Weapon_ForEachSelected(GearPtr block)
{
    GearPtr b= block;
    uint32_t saved = b->selectedSlot.u32;
    uint32_t first;

    Weapon_SelectNext(b, 0);
    first = b->selectedSlot.u32;
    do {
        WSlotPtr rec = W7Q_RECORD(b, b->selectedSlot.u32);
        const WeaponDef *type = Weapon_Get((int32_t)(rec->weaponKind.u32));

        if (rec->state.s32 == 1)
            W7q_SetUpRecord(b, rec, type);
        Weapon_SelectNext(b, 0);
    } while (b->selectedSlot.u32 != first);
    b->selectedSlot.u32 = saved;
}

// FUNCTION: HGSIM 0x100d666d
void __cdecl Weapon_CheckLocks(GearPtr block)
{
    GearPtr b= block;
    int32_t count;
    int32_t i;

    if (b == 0)
        return;
    count = b->slotCount.s32;
    for (i = 0; i < count; i++) {
        WSlotPtr rec = W7Q_RECORD(b, i);
        const WeaponDef *type = Weapon_Get((int32_t)(rec->weaponKind.u32));

        if (rec->state.s32 == 1)
            W7q_SetUpRecord(b, rec, type);
    }
}
