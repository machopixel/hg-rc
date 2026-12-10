#include "audio_get.h"
#include "../data/units.h"
#include "hudobj_fill.h"
#include "mission_clear.h"
#include "unit_can.h"
#include "group_pick.h"
#include "image_free.h"
#include "../misc/fns_1004.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../data/missions.h"
#include "../data/groups.h"
#include "../data/netgame.h"
#include "../data/world.h"
#include "../data/game9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "group_leader_3.h"
#include "unit_find.h"
#include "../mission/mission_clear.h"

/* The record passes when its dword +0x14 is 2, or 3 and its +0xc is the current player [0x1017b8c8]. */
static int W9d_Selectable(UnitPtr rec)
{
    if (rec->driver.u32 == 2)
        return 1;
    return rec->driver.u32 == 3 && rec->owner.u32 == g_playerSelf;
}

/* The group's record is kept out when [0x1015d120 + index * 4] is set and PTRTAB(idx) +0x14 is 0 or 1. */
static int W9d_Held(int index, int16_t idx)
{
    UnitPtr p = PTRTAB((int32_t)idx);

    if (p->driver.u32 != 0 && p->driver.u32 != 1)
        return 0;
    return g_selectFlags[index] != 0;
}

static void W9d_Apply(UnitPtr rec, int16_t idx, uint32_t mode, uint16_t sel, uint32_t flags)
{
    if (rec->number.s32 == (int32_t)idx && mode == 5)
        Unit_QueueAction((void *)(uintptr_t)rec, 0, 0);
    else
        Unit_QueueAction((void *)(uintptr_t)rec, (int16_t)mode, (int16_t)sel);
    rec->orderFlags.u32 = rec->orderFlags.u32 & 0xfffffffcu;
    rec->orderFlags.u32 = rec->orderFlags.u32 | flags;
    Nav_Release((void *)(uintptr_t)rec);
}

// FUNCTION: HGSIM 0x10016632
void __cdecl Group_ApplySelection(int index)
{
    uint16_t sel = 0;
    int16_t idx;
    UnitPtr list[8]; /* the original's 0x20-byte list; Group_Members fills entries 0..count-1 and maybe 4 */
    int count;
    MissionSide *table;
    int32_t entry;
    uint16_t kind;
    uint32_t mode;
    uint32_t flags;
    int bit;
    int i;

    idx = (int16_t)Group_Leader(index);
    if (idx == -1) {
        idx = (int16_t)Group_PickLeader(index);
        if (idx == -1)
            return;
    }
    count = Group_Members(index, list, 1);
    if (count == 0)
        return;
    table = &g_missions.sides[index];
    entry = g_missions.currentRow[index];
    if (entry != -1)
        kind = (uint16_t)table->rows[entry].type;
    else
        kind = 0x200;
    if (kind == 0x400) {
        mode = 10;
    } else if (kind == 0x800 || kind == 0x10) {
        mode = 11;
    } else {
        sel = (uint16_t)(idx | 0x200);
        mode = 5;
    }
    /* the original reads the entry's order flags even when the selection is -1 (row -1, g_missionRowNone) */
    flags = 0x40 | (uint32_t)Side_Other((int)Mission_Row(index, entry)->orderFlags);
    for (bit = 0; bit < 16; bit++) {
        if ((kind & (1u << bit)) != 0)
            break;
    }
    for (i = 0; i < count; i++) {
        UnitPtr rec = list[i];

        if (!W9d_Selectable(rec))
            continue;
        Unit_SetActionSet((void *)(uintptr_t)rec, 2, (int16_t)(bit + 1), idx);
        if (g_netActive != 0) {
            /* 1.2 (0x1000f7d8): the network game's own list entry ([0x1014c99c]) is never held back */
            if (W9d_Held(index, idx) && ((int32_t)g_spawnPlayer) != i)
                continue;
        } else if ((int32_t)idx == ((s32a)g_playerSelf) && g_selectFlags[index] != 0) {
            continue;
        }
        W9d_Apply(rec, idx, mode, sel, flags);
    }
    if (g_groups[index].hasExtra != 0) {
        UnitPtr rec = list[4];

        if (W9d_Selectable(rec)) {
            Unit_SetActionSet((void *)(uintptr_t)rec, 2, (int16_t)(bit + 1), idx);
            if (!W9d_Held(index, idx))
                W9d_Apply(rec, idx, mode, sel, flags);
        }
    }
    if (g_netActive != 0) {
        int k = Group_Leader(index);
        UnitPtr p = PTRTAB(k);

        if ((p->driver.u32 == 0 || p->driver.u32 == 1) && kind != 0x10)
            g_selectFlags[index] = 1;
    } else {
        if (Group_Leader(index) == ((s32a)g_playerSelf) && kind != 0x10)
            g_selectFlags[index] = 1;
    }
}
