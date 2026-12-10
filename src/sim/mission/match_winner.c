#include "../gear/net_on.h"
#include "../data/matchstats.h"
#include "../data/units.h"
#include "../misc/fns_1004.h"
#include "../util/access.h"
#include "../data/groups.h"
#include "../data/hud.h"
#include "../data/gear.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "match_winner.h"

// FUNCTION: HGSIM 0x100429d5
uint32_t __cdecl Match_WinnerSide(void)
{
    UnitPtr rec;
    uint32_t offset;

    if (STATS->scorer.s32 == -1)
        return 0;
    rec = PTRTAB(STATS->scorer.u32);
    offset = rec->group.u32 * (uint32_t)sizeof(Group);     /* (the original's eax: the high bytes of the result) */
    return (offset & 0xffffff00u) | (g_groups[rec->group.u32].notLocal == 0 ? 2 : 3);
}
