#include "group_tick.h"
#include "../data/units.h"
#include "mission_clear.h"
#include "unit_can.h"
#include "../sound/menu_set.h"
#include "image_free.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/obj_bounds.h"
#include "../misc/fns_1004.h"
#include "../data/missions.h"
#include "../data/game9.h"
#include "group_leader_3.h"
#include "group_try.h"
#include "unit_find.h"
#include "../mission/mission_clear.h"
#include "../weapon/shot_release.h"
#include "../weapon/weapon_slot_3.h"

// FUNCTION: HGSIM 0x10017263
void __cdecl Group_Tick(int index)
{
    UnitPtr list[8];
    const MissionRow *entry;
    uint32_t flags, bits;
    UnitPtr target;
    UnitPtr rec;
    int32_t idx, sel, n, i, j, need, f;
    int16_t kind, mode;
    uint16_t word;

    idx = Group_Leader(index);
    if (idx == -1)
        return;
    rec = PTRTAB(idx);
    if (rec->at1a0.s16 != 0) {
        Group_Order(index, (const uint16_t *)(UADDR(rec, at1a0)));
        rec->at1a0.u16 = 0;
    }
    if (idx == ((s32a)g_playerSelf))
        return;
    if (rec->driver.s32 == 0 || rec->driver.s32 == 1)
        return;
    sel = g_missions.currentRow[index];
    if (sel == -1)
        return;
    entry = &g_missions.sides[index].rows[sel];
    flags = entry->type;
    if (flags == 0 || (flags & 0xe10) != 0)
        return;
    n = Group_Members(index, list, 0);
    if (n == 0)
        return;
    f = (int32_t)flags;
    word = 0;
    for (i = 0; i < (int32_t)entry->idCount && word == 0; i++) {
        need = (int32_t)entry->needCount;
        if (need == 0)
            need = n;
        word = entry->ids[i];
        if (Group_KeyAllowed((unsigned)index, word, f) != 0) {
            word = 0;
            continue;
        }
        for (j = 0; j < n && need != 0; j++) {
            rec = list[j];
            if (rec->partnerKey.u16 != word)
                continue;
            kind = rec->orderState.s16;
            if (f <= 4) {
                if (f == 4) {
                    if (kind == 7)
                        need--;
                } else if (f > 0 && f <= 2) {
                    if (kind == 2 || kind == 3)
                        need--;
                }
            } else if (f <= 0x20) {
                if (f == 0x20) {
                    if (kind == 8)
                        need--;
                } else if (f == 8) {
                    if (kind == 2)
                        need--;
                }
            } else if (f <= 0x200) {
                if ((f == 0x200 || f == 0x100) && kind == 8)
                    need--;
            } else if (f <= 0x1000) {
                if (f == 0x1000)
                    need--;
                else if (f == 0x400 && kind == 8)
                    need--;
            } else if (f == 0x2000) {
                if (kind == 4)
                    need--;
            } else if (f == 0x4000) {
                if (kind == 2 || kind == 3)
                    need--;
            }
        }
        if (need == 0)
            word = 0;
    }
    if (word == 0)
        return;
    target = 0;
    for (i = 0; i < n; i++) {
        rec = list[i];
        if (rec->orderState.s16 != 0) {
            if (rec->orderState.s16 != 5)
                continue;
            if (Weapon_AnyReady(rec->gearRec) != 0)
                continue;
        }
        if (rec == PTRTAB(idx))
            continue;
        target = rec;
        break;
    }
    if (target == 0) {
        if (UNIT(idx)->orderState.s16 != 0)
            return;
        if (Weapon_AnyReady(UNIT(idx)->gearRec) != 0)
            return;
        target = PTRTAB(idx);
    }
    for (i = 0; i < 16; i++) {
        if ((flags & (1u << i)) != 0) {
            int16_t other = (int16_t)Group_Leader(index);

            Unit_SetActionSet(target, 2, (int16_t)(i + 1), other);
            break;
        }
    }
    bits = 0x40 | (uint32_t)Side_Other((int32_t)entry->orderFlags);
    mode = -1;
    if (f <= 4) {
        if (f == 4)
            mode = 7;
        else if (f > 0 && f <= 2)
            mode = 2;
    } else if (f <= 0x20) {
        if (f == 0x20)
            mode = 8;
        else if (f == 8)
            mode = 2;
    } else if (f <= 0x200) {
        if (f == 0x200 || f == 0x100)
            mode = 8;
    } else if (f <= 0x1000) {
        if (f == 0x1000) {
            mode = 0;
            Blast_Radius(target);
        } else if (f == 0x400) {
            mode = 8;
        }
    } else if (f == 0x2000) {
        mode = 4;
    } else if (f == 0x4000) {
        mode = 2;
    }
    if (mode != -1) {
        Unit_QueueAction(target, mode, (int16_t)word);
        target->orderFlags.u32 |= bits;
    }
}
