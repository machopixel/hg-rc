#include "../mission/objective_update.h"
#include "../data/targetrecord.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/objectives.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "target_link.h"

/* Sets bit 30 of *link when it names a live object whose dword +8 is id. */
static int MarkLinked(uint32_t link, u32a *linkAddr, int32_t id)
{
    int32_t n;
    UnitPtr other;

    if ((link & 0x80000000u) != 0 || (link & 0x40000000u) != 0)
        return 0;
    n = (int16_t)(link & 0xffff);
    if (n < 0 || n >= 0x19 || n >= g_unitCount)
        return 0;
    other = PTRTAB(n);
    if (other == 0 || other->group.s32 != id)
        return 0;
    *linkAddr = *linkAddr | 0x40000000u;
    return 1;
}

// FUNCTION: HGSIM 0x10079c86
int __cdecl Target_LinkOf(const uint8_t *a, int32_t b)
{
    uint32_t index = a[0];
    uint32_t kind = (uint32_t)a[1] << 8;
    u32a *addr;      /* the word with the link bits: a unit's +0x150 (1.0) or a slot's +0x4c */

    if (kind == 0x200) {
        addr = (u32a *)UADDR(PTRTAB(index), effectNumber);
        return MarkLinked(*addr, addr, b);
    }
    if (kind == 0x400) {
        addr = (u32a *)&TGT_AT(index)->lastHit;
        return MarkLinked(*addr, addr, b);
    }
    return 0;
}
