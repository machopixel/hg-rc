#include "ai_better.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "ai_defs.h"
#include "../hud/render_submit.h"
#include "weapon_select.h"
#include "weapon_select_2.h"
#include "../data/weapons.h"
#include "../data/debug.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../weapon/weapon_select.h"
#include "../weapon/weapon_select_2.h"
#include "../weapon/weapon_in.h"

#define RECORD(owner, i) (WSLOT_AT((owner)->slots, (uint32_t)(i)))

// FUNCTION: HGSIM 0x1000b9f1
int __cdecl Ai_PickReadyWeapon(GearPtr obj, int *record, int *entryIndex, const WeaponDef **entry, WSlotPtr *recordAddr)
{
    WSlotPtr rec;
    UnitPtr base;
    const WeaponDef *ent;
    int current, index;

    if (obj == 0)
        return 0;
    base = obj->unit;
    if (g_netActive != 0 && base->driver.s32 == 3 && (int16_t)(base->partnerKey.u16 & 0xf00) == 0x200) {
        int16_t other = (int16_t)(base->partnerKey.u16 & 0xff);
        UnitPtr o = PTRTAB(other);

        if (o != 0 && (o->driver.s32 == 0 || o->driver.s32 == 1) && base->owner.s32 != other)
            return 0;
    }
    if (obj->selectedSlot.s32 == -1)
        return 0;
    current = obj->selectedSlot.s32;
    rec = RECORD(obj, current);
    index = rec->weaponKind.s32;
    ent = Weapon_Get((int32_t)(index));
    {
        int state = Weapon_InRange(base, (uint8_t *)ent);

        if (state < 1 || state > 2)
            return 0;
    }
    if (Weapon_SelectedReady(obj) != 1 || rec->at020.s32 == 0 || obj->at4dc.s32 > ((s32a)g_simTime))
        return 0;
    if (record)
        *record = current;
    if (entryIndex)
        *entryIndex = index;
    if (entry)
        *entry = ent;
    if (recordAddr)
        *recordAddr = rec;
    return 1;
}

// FUNCTION: HGSIM 0x1000bf73
int __cdecl Ai_MarkWeapons(UnitPtr obj, int *flag)
{
    GearPtr owner = obj->gearRec;
    int16_t best = 0;
    int16_t i;
    int found = 0;
    float total = 0.0f;
    uint32_t bonusBits = 0;

    for (i = 0; i < owner->slotCount.s32; i = (int16_t)(i + 1)) {
        WSlotPtr rec = RECORD(owner, (int32_t)i);
        int16_t kind = (int16_t)rec->weaponKind.u16;
        const WeaponDef *ent = Weapon_Get((int32_t)((int32_t)kind));

        rec->group.u32 = 0;
        if (obj->selection.s32 == -1 || (obj->selection.u32 & 0x1000) != 0)
            continue;
        if (Weapon_InRange(obj, (uint8_t *)ent) != 2 || rec->at020.u32 == 0 || rec->state.s32 == -1)
            continue;
        if (obj->number.s32 != ((s32a)g_playerSelf)) {
            double limit = ((double)owner->throttle.f32 + (double)total) + (double)ent->value44.f;

            if (!((double)obj->at1e4 > limit)) {
                found = 0;
                break;
            }
        }
        found = 1;
        rec->group.u32 = 1;
        total = (float)((double)total + (double)ent->value44.f);
        if (best == 0 && (ent->flags86.u & 1) != 0 && rec->state.s32 == 1)
            best = (int16_t)(i + 1);
        if (kind == 0x16)
            bonusBits = 0x3ff00000u;
        if (kind == 0x14)
            bonusBits = 0x40700000u;
    }
    if (found) {
        f32a *target = &obj->control->at000.f32;

        *target = (float)((double)*target + (double)BitsToFloat(bonusBits));
        if (best != 0)
            owner->selectedSlot.s32 = (int32_t)best - 1;
        else
            Weapon_SelectGroup(owner, 1);
    } else {
        Weapon_SelectNext(owner, 1);
    }
    if (found && best != 0)
        *flag = 1;
    return found;
}

// FUNCTION: HGSIM 0x1000ce13
int __cdecl Ai_BetterWeaponExists(UnitPtr obj, WSlotPtr recs, WSlotPtr skip, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        WSlotPtr rec = WSLOT_AT(recs, (uint32_t)i);
        const WeaponDef *ent = Weapon_Get((int32_t)(rec->weaponKind.s32));

        if (rec == skip)
            continue;
        if (ent->value78.u <= Weapon_Get((int32_t)(skip->weaponKind.s32))->value78.u)
            continue;
        if (Weapon_InRange(obj, (uint8_t *)ent) == 2)
            return 1;
    }
    return 0;
}
