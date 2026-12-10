#include "../world/grid_quad.h"
#include "../data/matchstats.h"
#include <string.h>
#include "../world/poly_bounds2.h"
#include "../world/part_list.h"
#include "../misc/fns.h"
#include "../world/collide_segment.h"
#include "../world/gear_copy.h"
#include "../util/access.h"
#include "../ai/segment_compute.h"
#include "../fx/fx_step_2.h"
#include "../hud/render_submit.h"
#include "../fx/palette_load.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../files/crt_f.h"
#include "net_send.h"
#include "../crt/hg_winheap.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw_2.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/consts9.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/view9.h"
#include "../crt/str_compare.h"
#include "net_game.h"
#include "net_object.h"

/* the 17 cleared blocks of 0x100 bytes, in the original's order (the 14th, "NR", clears the "DR" buffer again, not
   its own); 1.2 (0x10031389) also allocates the "DI" message buffer (its [0x10131504], g_net10DiBuf) after the
   third, the {0, 0} entry here, and its "AK" buffer after the fifth (ours is the static g_w34AkBuf) */
static uint8_t **const W10_3BLOCKS[18][2] = {
    {&g_netMsgDA, &g_netMsgDA}, {&g_netMsgWE, &g_netMsgWE}, {&g_netMsgDM, &g_netMsgDM}, {0, 0}, {&g_netMsgKI, &g_netMsgKI},
    {&g_netMsgCO, &g_netMsgCO}, {&g_netMsgCA, &g_netMsgCA}, {&g_netMsgTC, &g_netMsgTC}, {&g_netMsgAI, &g_netMsgAI},
    {&g_netMsgDS, &g_netMsgDS}, {&g_netMsgRG, &g_netMsgRG}, {&g_netMsgOR, &g_netMsgOR}, {&g_netMsgPU, &g_netMsgPU},
    {&g_netMsgDR, &g_netMsgDR}, {&g_netMsgNR, &g_netMsgDR}, {&g_netMsgSN, &g_netMsgSN}, {&g_netMsgCH, &g_netMsgCH},
    {&g_netMsgShort, &g_netMsgShort},
};

// FUNCTION: HGSIM 0x1003dc19
void __cdecl Net_GameStart(void *game)
{
    int seen = 0, i, k;
    uint16_t id;

    if (game != 0) {
        g_netGame = (NetGame *)game;
        g_netGameGiven = 1;
    }
    if (g_netActive == 0) {
        g_netSetupFlags |= 1;
        return;
    }
    for (i = 0; i < NET10_PLAYERS; i++) {     /* 1.2: 10 players, its own tables (1.0: 8, 0x1015db00 ...) */
        g_net10Heard[i] = 0;
        g_net10Mark[i] = 0;
        g_net10Ready[i] = 0;
        g_net10Left[i] = 0;
    }
    STATS->unitCount = *((u16a *)&g_unitCount);
    g_netLag = 0;
    g_netFirstBlockSize = 0x42;
    for (i = 0; i < 18; i++) {
        void *block = Hg_HeapAlloc(g_heapCurrent, 1, 0x100);

        if (W10_3BLOCKS[i][0] == 0) {
            g_net10DiBuf = (uint8_t *)block;
            if (block == 0)
                return;
            Mem_Fill(block, 0, 0x100);
            continue;
        }
        *W10_3BLOCKS[i][0] = (uint8_t *)block;
        if (block == 0)
            return;
        Mem_Fill(*W10_3BLOCKS[i][1], 0, i == 0 ? g_netFirstBlockSize : 0x100);
        if (i == 14)
            g_netSnSize = 0x27;
    }
    g_netRecv = (uint8_t *)Hg_HeapAlloc(g_heapCurrent, 1, 0x100);
    if (g_netRecv == 0)
        return;
    for (i = 0; i < NET10_PLAYERS; i++) {
        g_net10Db20[i] = 0;
        g_net10SnStamp[i] = 0;
        for (k = 0; k < 0x16; k++)              /* 1.2: the whole row */
            g_net10Row[i][k] = 0;
        for (k = 0; k < 0xd1; k++)              /* 1.2: the last "DI" message sent per player */
            g_net10DiSent[i][k] = 0;
    }
    g_playerSelf = Net_ObjectOfKey((int16_t)g_netGame->ownKey);
    g_netHostKey = 0xfa01;
    for (i = 0; i < g_netGame->playerCount; i++) {
        id = g_netGame->keys[(uint32_t)i];
        if (id == 0xfa01)
            continue;
        if (seen) {
            if (id < g_netHostKey)
                g_netHostKey = id;
        } else {
            seen = 1;
            g_netHostKey = id;
        }
    }
    g_netOwnKey = g_netGame->ownKey;
    if (g_netHostKey == g_netOwnKey) {
        g_netRole = 1;
        g_timerMode = 0;
    } else {
        g_netRole = 2;
        g_timerMode = 2;
    }
}
