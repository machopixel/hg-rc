#include "../data/unitactions.h"
#include "unit_can.h"
#include "../data/targetrecord.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "group_profile.h"
#include "../util/access.h"
#include "../data/readout.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x100119a7
void __cdecl Unit_RebuildActions(UnitPtr obj)
{
    uint32_t flag = 0; /* shared by both inner searches, as the original's single stack slot */
    int16_t k;

    ACTION_LIST(obj)[0] = 0;
    for (k = 2; k >= 0; k--) {
        const ActionSet *set = obj->actionSets[k];
        uint16_t count;
        int16_t i = 0;
        int16_t used = 0;
        int16_t n = 0;
        uint8_t *item;   /* the item, stepped by bytes */
        int16_t done;

        if (set == 0)
            continue;
        count = ASET(set)->count;
        for (;;) {
            uint16_t left = count;

            count--;
            if (left == 0)
                break;
            flag = ASET_STATE(set, i)->state == obj->orderState.s16;
            if (flag != 0) {
                n = ASET_STATE(set, i)->count;
                break;
            }
            used = (int16_t)(used + ASET_STATE(set, i)->count);
            i++;
        }
        if (flag == 0)
            continue;
        item = (uint8_t *)&((ActionItem *)ASET(set)->items)[used];
        for (done = 0; done < n; done++, item += sizeof(ActionItem)) {
            int16_t j = 0;

            if (AITEM(item)->kind == 0)
                break;
            flag = 0;
            while (flag == 0 && ACTION_LIST(obj)[j] != 0) {
                const ActionItem *other = ACTION_LIST(obj)[j];

                if (AITEM(other)->key1 == AITEM(item)->key1 && AITEM(other)->kind == AITEM(item)->kind)
                    flag = 1;
                j++;
            }
            if (flag == 0) {
                ACTION_LIST(obj)[j] = (ActionItem *)item;
                ACTION_LIST(obj)[j + 1] = 0;
            }
        }
    }
}

// FUNCTION: HGSIM 0x10013f2a
UnitKey __cdecl Unit_FindAttacker(UnitPtr obj)
{
    int16_t key = (int16_t)obj->number.u16;
    UnitPtr *slot = &PTRTAB_SLOT(0);
    int16_t i;

    for (i = 0; i < g_unitCount; i++, slot++) {
        UnitPtr rec = *slot;   /* the table slot itself */

        if (rec == 0)
            continue;
        if ((rec->flags.s16 & 6) != 0)
            continue;
        if (rec->partnerKey.u16 != ((uint32_t)(int32_t)key | 0x200))
            continue;
        if (Unit_SameSide((int32_t)rec->number.u32, key) != 0)
            continue;
        if (rec->orderState.s16 != 3)
            continue;
        return (UnitKey)(rec->number.u32 | 0x200);
    }
    return -1;
}

// FUNCTION: HGSIM 0x100152fc
int __cdecl Group_KeyAllowed(unsigned a, unsigned b, int c)
{
    uint32_t kind = (b & 0xffff) & 0xff00;
    uint32_t index = (b & 0xffff) & 0xff;
    uint8_t *flags1 = 0; /* address of the word holding the request bits */
    uint8_t *flags2 = 0; /* address of the word holding the per-number bits */
    int result = 1;
    int16_t mask = 0;

    if ((kind & 0xf000) != 0)
        return 1;
    if (c == 0x4000) {
        u32a *p = 0;      /* the word with the request bit: a unit's +0x150 (1.0) or a slot's +0x4c */

        if (kind == 0x200)
            p = (u32a *)UADDR(PTRTAB(index), effectNumber);
        else if (kind == 0x400)
            p = (u32a *)&TGT_AT(index)->lastHit;
        if ((*p & 0x40000000) == 0x40000000) {
            *p = *p & 0xbfffffffu;
            return 1;
        }
        return 0;
    }
    if (kind == 0x100) {
        flags1 = (uint8_t *)&g_nav.points[index].flags;
        flags2 = (uint8_t *)&g_nav.points[index].sides;
    } else if (kind == 0x200) {
        flags1 = UADDR(PTRTAB(index), flags);
        flags2 = (uint8_t *)(&(PTRTAB(index))->flags.u16 + 1);   /* the flag word's upper half (+0x1a) */
    } else if (kind == 0x400) {
        flags1 = (uint8_t *)&TGT_AT(index)->flags;
        flags2 = (uint8_t *)&TGT_AT(index)->groupBits;
    }
    if (flags1 == 0)
        return 1;
    if (c > 4) {
        if (c == 8 || c == 0x100) {
            if (kind == 0x200 || kind == 0x400 || kind == 0x100)
                mask = 0x20;
            goto test;
        }
        if (c != 0x1000)
            goto test;
    } else if (c != 4) {
        if (c <= 0 || c > 2)
            goto test;
    }
    if (kind == 0x200)
        mask = 4;
    else if (kind == 0x400)
        mask = 4;
    else if (kind == 0x100) {
        flags1 = 0;
        result = 0;
    }
test:
    if (flags1 != 0) {
        if ((S16(flags1, 0) & mask) == 0)
            result = 0;
        else if (((uint32_t)(int32_t)S16(flags2, 0) & (1u << (a & 0x1f))) == 0 && (c == 8 || c == 0x100))
            result = 0;
    }
    return result;
}

static const int16_t (*const kSlotTables[10])[2] = {
    g_slotTable1, g_slotTable2, g_slotTable3, g_slotTable4, g_slotTable5,
    g_slotTable6, 0, g_slotTable5, g_slotTable1, g_slotTable4,
};

// FUNCTION: HGSIM 0x10016a6b
void __cdecl Unit_SetActionSet(UnitPtr obj, int16_t slot, int16_t sel, int16_t other)
{
    uint32_t kind;
    uint32_t differs;
    const int16_t (*table)[2];

    if (sel == -1) {
        obj->actionSets[slot] = 0;
        return;
    }
    differs = obj->number.s32 != (int32_t)other;
    kind = obj->kind.u32 - 1;
    if (kind > 9)
        return;
    table = kSlotTables[kind];
    if (table == 0)
        return;
    obj->actionSets[slot] =
        g_tableValues[table[sel][differs]];   /* the table's {same, other} pair for sel */
}
