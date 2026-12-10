#include "group_give.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "unit_pick.h"
#include "../misc/fns_1004.h"
#include "../misc/math_abs.h"
#include "../data/missions.h"
#include "../data/groups.h"
#include "group_leader_3.h"
#include "unit_find.h"
#include "../crt/math_abs.h"
#include "../weapon/weapon_slot_3.h"

/* A member may take the key: not in state 2 or 3, Weapon_AnyReady says 0 on its block, and dword +0x1b2 is set. */
static int Eligible(UnitPtr m)
{
    if (m->orderState.s16 == 2 || m->orderState.s16 == 3)
        return 0;
    if (Weapon_AnyReady((void *)(uintptr_t)m->gearRec) != 0)
        return 0;
    return m->at1b2 != 0;
}

// FUNCTION: HGSIM 0x10016de7
int __cdecl Group_GiveOrder(int kind, uint32_t key)
{
    UnitPtr members[9];
    const Group *group;
    UnitPtr m;
    int32_t idx, n, i, bestId, bestDist;
    uint32_t ref = 0;

    if ((key & 0xffffu & 0xf000u) != 0)
        return 0;
    idx = Group_Leader(kind);
    if (idx == -1)
        return 0;
    n = Group_Members(kind, members, 1);
    if (n == 0)
        return 0;
    if ((key & 0xffffu & 0xf00u) == 0x200u)
        ref = UNIT(key & 0xffffu & 0xffu)->at1ac;
    if ((int32_t)Mission_Row(kind, g_missions.currentRow[kind])->type == 4) {
        int found = 0;
        const MissionRow *entry;
        int32_t limit;

        group = &g_groups[kind];
        entry = Mission_Row(kind, g_missions.currentRow[kind]);
        limit = (int32_t)entry->needCount;
        if (limit == 0)
            limit = n;
        for (i = 0; i < n && limit != 0; i++) {
            m = members[i];
            if (Eligible(m)) {
                Unit_StartAction(m, 2, (int16_t)key, 1);
                found = 1;
            }
        }
        if (group->hasExtra != 0) {
            m = members[4];
            if (Eligible(m)) {
                Unit_StartAction(m, 2, (int16_t)key, 1);
                found = 1;
            }
        }
        return found;
    }
    group = &g_groups[kind];
    bestId = -1;
    bestDist = 0x7fff;
    for (i = 0; i < n; i++) {
        int32_t d;

        m = members[i];
        if (m->number.s32 == idx || (m->orderFlags.u32 & 3) != 0 || !Eligible(m))
            continue;
        d = (int32_t)((uint32_t)m->at1ac - ref);
        if (Math_AbsInt_100fd100(d) < bestDist) {
            bestDist = Math_AbsInt_100fd100(d);
            bestId = m->number.s32;
        }
    }
    if (group->hasExtra != 0) {
        m = members[4];
        if (m->number.s32 != idx && (m->orderFlags.u32 & 3) == 0 && Eligible(m)) {
            int32_t d = (int32_t)((uint32_t)m->at1ac - ref);

            if (Math_AbsInt_100fd100(d) < bestDist) {
                bestDist = Math_AbsInt_100fd100(d);
                bestId = m->number.s32;
            }
        }
    }
    if (bestId != -1) {
        m = PTRTAB(bestId);
    } else {
        m = PTRTAB(idx);
        if ((m->orderFlags.u32 & 3) != 0 || !Eligible(m))
            m = 0;
    }
    if (m == 0)
        return 0;
    Unit_StartAction(m, 2, (int16_t)key, 1);
    m->orderFlags.u32 |= 0x20;
    m->orderFlags.u32 &= ~0x40u;
    return 1;
}
