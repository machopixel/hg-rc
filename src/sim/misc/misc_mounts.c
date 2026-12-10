#include "../gear/gear_close_2.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "misc_mounts.h"

/*
 * Deliberate fix of an original bug: which part each weapon slot of a gear built by the design loader
 * 0x1005bb7a sits on. Kept here on the C side, so the game's memory stays as in the original.
 */
#define W22M_MAX 512

static struct W22Mount {
    WSlotPtr slot;
    GearPtr gear;
    int32_t part;
    uint32_t kind;
} g_w22Mounts[W22M_MAX];

void(__cdecl *g_simWeaponOffObserver)(int32_t unitId, int32_t slotIndex, int32_t part);

static struct W22Mount *W22m_Find(WSlotPtr slot)
{
    int i;

    for (i = 0; i < W22M_MAX; i++)
        if (g_w22Mounts[i].slot == slot)
            return &g_w22Mounts[i];
    return 0;
}

void __cdecl Sim_NoteWeaponMount(GearPtr gear, WSlotPtr slot, int32_t part)
{
    struct W22Mount *m = W22m_Find(slot);

    if (m == 0)
        m = W22m_Find(0);
    if (m == 0)
        return;
    m->slot = slot;
    m->gear = gear;
    m->part = part;
    m->kind = slot->at034;
}

void __cdecl Sim_ForgetWeaponMount(WSlotPtr slot)
{
    struct W22Mount *m = W22m_Find(slot);

    if (m != 0)
        m->slot = 0;
}

WSlotPtr __cdecl Sim_FindWeaponMount(GearPtr gear, int32_t part)
{
    WSlotPtr first = gear->slots;
    int i;

    for (i = 0; i < W22M_MAX; i++) {
        const struct W22Mount *m = &g_w22Mounts[i];

        if (m->slot == 0 || m->gear != gear || m->part != part)
            continue;
        /* still that gear's slot, with the same weapon in it */
        if ((uintptr_t)m->slot < (uintptr_t)first || (uintptr_t)m->slot >= (uintptr_t)WSLOT_AT(first, 8) ||
            (uint32_t)((uintptr_t)m->slot - (uintptr_t)first) % 0x128 != 0)
            continue;
        if (m->slot->at034 != m->kind || m->slot->weaponKind.s32 < 0)
            continue;
        return m->slot;
    }
    return 0;
}
