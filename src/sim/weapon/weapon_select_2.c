#include "../ai/weapon_select_2.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/weapons.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "weapon_select_2.h"

#define RECORDS(block) (block)->slots
#define SELECTED(block) (block)->selectedSlot.u32
#define RECORD(block, i) WSLOT_AT(RECORDS(block), (uint32_t)(i))

// FUNCTION: HGSIM 0x100d63fa
void __cdecl Weapon_ApplySelection(GearPtr block)
{
    int i;

    for (i = 0; i < 8; i++) {
        WSlotPtr rec;
        const WeaponDef *info;

        if ((*(u32a *)(((uint8_t *)g_selectWords) + ((uint32_t)i * 4u))) == 0)
            continue;
        (*(u32a *)(((uint8_t *)g_selectWords) + ((uint32_t)i * 4u))) = 0;
        rec = RECORD(block, i);
        info = Weapon_Get((int32_t)(rec->weaponKind.u32));
        if (rec->state.s32 == -1 && g_netActive == 0)
            continue;
        rec->state.u32 = 2;
        rec->at02c.u32 = info->ammoScale.u;
        rec->at010.u32 = 0;
        if ((info->flags86.u & 1) != 0 && (block->stateFlags & 0x80) != 0) {
            rec->at018 = (block->unit)->selection.u32 & 0xff;
            rec->at01c = (block->unit)->selection.u32 & 0xf00;
        } else {
            rec->at01c = 0;
            rec->at018 = 0;
        }
    }
}

// FUNCTION: HGSIM 0x100d5f40
void __cdecl Weapon_SelectNextInGroup(GearPtr block)
{
    int32_t start;
    int32_t slot;
    int found = 0;
    int i;

    if (block->slotCount.s32 <= 0)
        return;
    start = (RECORD(block, SELECTED(block)))->group.s32;
    slot = (int32_t)((uint32_t)start + 1u) % 8;
    while (slot != start && !found) {
        for (i = 0; i < 8 && !found; i++) {
            int32_t n = (RECORD(block, i))->weaponKind.s32;
            WSlotPtr rec;
        const WeaponDef *info;

            if (n < 0)
                continue;
            info = Weapon_Get((int32_t)(n));
            rec = RECORD(block, i);
            if (rec->inUse.s32 != -1 && rec->group.s32 == slot && rec->state.s32 != -1
                && (info->flags.u & 4) != 0) {
                found = 1;
                SELECTED(block) = (uint32_t)i;
            }
        }
        slot = (int32_t)((uint32_t)slot + 1u) % 8;
    }
}

// FUNCTION: HGSIM 0x100d63d4
void __cdecl Weapon_SelectNextOwn(void)
{
    Weapon_SelectNextInGroup((void *)(uintptr_t)UNIT(g_playerSelf)->gearRec);
}

// FUNCTION: HGSIM 0x100d5cc1
void __cdecl Weapon_SelectNext(GearPtr block, int flag)
{
    int found = 0;
    int j;
    int32_t current, slot, t;

    if (block->slotCount.s32 <= 0)
        return;
    current = block->selectedSlot.s32;
    slot = (RECORD(block, SELECTED(block)))->group.s32;
    t = current;
    for (j = 1; j < 8; j++) {
        WSlotPtr rec;
        const WeaponDef *info;

        t = (int32_t)((uint32_t)t + 1u) % 8;
        rec = RECORD(block, t);
        if (rec->weaponKind.s32 < 0)
            continue;
        info = Weapon_Get((int32_t)(rec->weaponKind.u32));
        if (rec->inUse.s32 != -1 && rec->group.s32 == slot && rec->state.s32 != -1 && t != current
            && (info->flags.u & 4) != 0) {
            found = 1;
            SELECTED(block) = (uint32_t)t;
            break;
        }
    }
    if (!found && flag != 0)
        Weapon_SelectNextInGroup(block);
}

// FUNCTION: HGSIM 0x100d5de5
void __cdecl Weapon_Cycle(GearPtr block)
{
    int count = 0;
    int j;

    if (block->slotCount.s32 <= 0)
        return;
    for (j = 0; j < 8; j++) {
        int32_t n;
        const WeaponDef *info;

        SELECTED(block) = SELECTED(block) + 1u;
        SELECTED(block) = (uint32_t)((int32_t)SELECTED(block) % 8);
        n = (RECORD(block, SELECTED(block)))->weaponKind.s32;
        if (n < 0)
            continue;
        if ((RECORD(block, SELECTED(block)))->state.s32 == -1)
            continue;
        info = Weapon_Get((int32_t)(n));
        if (g_unitRequests != 0 && (block->unit)->number.u32 == g_playerSelf)
            return;
        if ((RECORD(block, SELECTED(block)))->inUse.s32 == -1)
            SELECTED(block) = 0;
        if ((RECORD(block, SELECTED(block)))->state.s32 != -1 && (info->flags.u & 4) != 0)
            return;
        count++;
        if (count == 8)
            return;
    }
}
