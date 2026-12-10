#include "misc_defs_3.h"
#include "../data/matchstats.h"
#include "../data/gameconfig.h"
#include "../data/missions.h"
#include "../util/access.h"
#include "../net/net_send.h"
#include "../data/hud.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/view9.h"

// FUNCTION: HGSIM 0x1007b02d
// FUNCTION: HGSIM12 0x10067f2d
void __cdecl Match_FindLeader(void)
{
    int32_t best = (int32_t)0xffff8001;
    MissionSide *block;
    uint32_t sum = 0;
    int has2 = 0;
    int32_t i;

    block = &g_missions.sides[g_ownSide];
    if (g_netActive == 0 || GAMECFG->teams != 0)
        return;
    for (i = 0; i < block->rowCount; i++) {
        const MissionRow *rec = &g_missions.sides[g_ownSide].rows[i];

        sum += rec->visible;
        if (rec->visible != 0 && rec->category == 2)
            has2 = 1;
    }
    if (has2 && sum == 1) {
        int32_t pick = 0;
        int32_t row, col;

        for (row = 0; row < 8; row++) {
            int32_t score = 0;

            for (col = 0; col < 8; col++) {
                int32_t v = U16(g_w34Kills, row * 0x14 + col * 2);

                if (row == col)
                    score -= v;
                else
                    score += v;
            }
            if (score > best) {
                best = score;
                pick = row;
            } else if (score == best) {
                pick = -2;
            }
        }
        STATS->scorer.s32 = pick;
    }
}

// FUNCTION: HGSIM 0x1007cbb9
int __cdecl Objective_IdAdded(void)
{
    return 1;
}
