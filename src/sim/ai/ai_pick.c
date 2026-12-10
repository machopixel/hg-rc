#include "ai_pick.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "fns.h"
#include "../world/model_level.h"
#include "../world/model_get.h"
#include "ai_better.h"
#include "mono_show.h"
#include "../sound/obj_free.h"
#include "weapon_select_2.h"
#include "../util/util.h"
#include "../util/x87_less.h"
#include "../util/access.h"
#include "../data/sight.h"
#include "../data/weapons.h"
#include "target_is.h"
#include "../weapon/weapon_select_2.h"
#include "../weapon/weapon_slot.h"
#include "../weapon/weapon_slot_3.h"
#include "../world/obj_free.h"
#include "../weapon/weapon_in.h"
static const float g_sight3Point75 = 3.75f;  /* (was 0x10111070) */
static const float g_sight1Point875 = 1.875f;  /* (was 0x1011106c) */

#define RECORD_OF(block, i) (WSLOT_AT((block)->slots, (uint32_t)(i)))

// FUNCTION: HGSIM 0x1000bba7
int __cdecl Ai_PickWeapon(UnitPtr obj, uint32_t *flag)
{
    GearPtr block = obj->gearRec;
    int32_t saved = -1;
    int32_t best_score = 0;
    int32_t best = -1;
    uint32_t best_78 = 0;
    int32_t best_20 = 0;
    int sel = -1;
    int kind = 0;
    const WeaponDef *entry = 0;
    WSlotPtr rec = 0;
    int result;
    int not_ready, own_kind, special, uses_slot, bit_400;
    int i;

    *flag = 0;
    saved = block->selectedSlot.s32;
    not_ready = Sight_Blocked(obj);
    own_kind = Target_IsKind9(obj);
    special = Weapon_SlotIsMissile((void *)(uintptr_t)block, saved);
    uses_slot = Target_IsVehicle(obj);
    bit_400 = (int)(obj->selection.u32 & 0x400);
    for (i = 0; i < block->slotCount.s32; i++) {
        int32_t score = 0;

        if (Ai_PickReadyWeapon((void *)(uintptr_t)block, &sel, &kind, &entry, &rec) != 0) {
            int32_t v20 = rec->at020.s32;
            uint32_t v78;

            if (best_20 != 0) {
                if (v20 == -1)
                    score += 2;
                else if (v20 > best_20)
                    score += 2;
            } else {
                score += 1;
            }
            if (not_ready == Weapon_SlotHasFlags((void *)(uintptr_t)block, sel, 0x40))
                score += 1;
            if (own_kind == Ai_KindClass((uint32_t)kind))
                score += 1;
            v78 = WDEF(entry)->value78.u;
            if (best_78 != 0) {
                if (own_kind != 0) {
                    if (v78 < best_78)
                        score += 5;
                } else if (v78 > best_78) {
                    score += 3;
                }
            } else {
                score += 1;
            }
            if (Weapon_SlotHasFlags((void *)(uintptr_t)block, sel, 1) != 0)
                score += 2;
            if (Weapon_SlotIsMissile((void *)(uintptr_t)block, sel) == 0) {
                if (special != 0)
                    score += 2;
                if (uses_slot != 0)
                    score += 1;
                if (bit_400 != 0)
                    score += 4;
            }
            if (score >= best_score) {
                best_20 = v20;
                best_score = score;
                best_78 = v78;
                best = sel;
            }
        }
        Weapon_SelectNext((void *)(uintptr_t)block, 1);
        if (block->selectedSlot.s32 == saved)
            break;
    }
    if (best != -1) {
        int32_t best_kind = (RECORD_OF(block, best))->weaponKind.s32;
        CtrlPtr value = obj->control;

        if (best_kind == 0x16)
            value->at000.f32 = (float)((double)value->at000.f32 + (double)g_sight1Point875);
        else if (best_kind == 0x14)
            value->at000.f32 = (float)((double)value->at000.f32 + (double)g_sight3Point75);
        else if (best_kind == 0x10)
            value->at000.f32 = (float)((double)value->at000.f32 + (double)g_sightZeroB);
        /* the entry of the last record Ai_PickReadyWeapon accepted, which need not be the selected one */
        if ((WDEF(entry)->flags86.u & 1) != 0)
            *flag = 1;
    }
    if (best == -1) {
        block->selectedSlot.s32 = saved;
        result = 0;
    } else {
        block->selectedSlot.s32 = best;
        result = 1;
    }
    if ((Weapon_Get((int32_t)((RECORD_OF(block, block->selectedSlot.u32))->weaponKind.u32))->flags86.u & 1) != 0)
        *flag = 1;
    return result;
}

// FUNCTION: HGSIM 0x1000ceb7
int __cdecl Ai_WeaponBlocked(UnitPtr obj)
{
    GearPtr block;
    WSlotPtr rec;
    int kind;
    const void *entry;
    int own_kind;
    int state;

    if (obj == 0)
        return 0;
    block = obj->gearRec;
    rec = RECORD_OF(block, block->selectedSlot.u32);
    kind = rec->weaponKind.s32;
    entry = (Weapon_Get((int32_t)(kind)));
    own_kind = Target_IsKind9(obj);
    state = Weapon_InRange(obj, BYTES(entry));
    if (state == 3 || state == 0)
        return 1;
    if (own_kind != Ai_KindClass((uint32_t)kind))
        return 1;
    /* the original then compares the entry's dword +0x10 with 0 and with 1 so that it always ends here */
    if (rec->at020.s32 <= 0)
        return 1;
    if (Ai_BetterWeaponExists(obj, block->slots, rec,
                     block->slotCount.s32) != 0)
        return 1;
    return 0;
}
