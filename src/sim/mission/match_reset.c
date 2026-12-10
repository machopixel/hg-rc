#include "../net/net_send.h"
#include "../util/hudobj_init.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/effects.h"
#include "../data/shots.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/matchstats.h"
#include "../crt/str_compare.h"
#include "match_reset.h"

// FUNCTION: HGSIM 0x10025d93
void __cdecl Match_ResetStats(void)
{
    Mem_Fill(&g_matchStats, 0, sizeof(g_matchStats));
    Mem_Fill(g_w34Kills, 0, sizeof(g_w34Kills));   /* 1.2 (0x100186d0 / 0x1001cf11): its record holds the table */
}
