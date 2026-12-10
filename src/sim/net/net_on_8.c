#include "../view/camera_mode.h"
#include "../data/gameconfig.h"
#include "../data/targetrecord.h"
#include "../data/units.h"
#include "../view/camera_reset.h"
#include "../view/camera_path.h"
#include "../view/camera_path_2.h"
#include "../view/camera_ground.h"
#include "../misc/fns_1004.h"
#include "../ai/clock_aux.h"
#include "../core/clock_reset.h"
#include "../gear/sound_play.h"
#include "hud_save.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../view/mat3x4_invert.h"
#include "../util/access.h"
#include "net_send.h"
#include "../world/collide_segment.h"
#include "../ai/entry_collect.h"
#include "../world/keyboard_flush.h"
#include "../data/camera.h"
#include "../data/debug.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../ai/target_destroyed.h"
#include "../core/clock_aux.h"
#include "../debug/error_system.h"
#include "net_on_8.h"
#include "../world/part_find.h"
#include "../../net/hgnet.h"

// FUNCTION: HGSIM 0x1004131b
void __cdecl Net_OnUnitPosition(const uint8_t *msg)
{
    UnitPtr entry;

    if (g_w34NetOver != 0)          /* 1.2 (0x10034fce): ignored once the game is over */
        return;

    if (PTRTAB(msg[2]) == 0)
        return;
    entry = PTRTAB(msg[2]);
    if (entry->number.u32 == g_playerSelf)
        return;
    if (entry->driver.u32 == 3 && entry->owner.u32 == g_playerSelf)
        return;
    if ((entry->flags.s16 & 2) != 0)
        return;
    if ((entry->flags.s16 & 4) != 0)
        return;
    Part_FindHardpoint(entry->gearRec, U32(msg, 4), msg[3]);
    Node_Update(entry->node);
}

// FUNCTION: HGSIM 0x10041b2d
void __cdecl Net_OnTargets(const uint8_t *msg, int slot)
{
    const uint8_t *p = msg + 2;
    int32_t stamp = S32(p, 0);
    int bit = 0;
    uint8_t bits;
    int i;

    if (g_w34NetOver != 0)          /* 1.2 (0x10035923): ignored once the game is over */
        return;

    p += 4;
    if (stamp <= g_net10SnStamp[slot])
        return;
    g_net10SnStamp[slot] = stamp;
    bits = *p;
    for (i = 0; i < 0xfe; i++) {
        if ((bits & 0x80) != 0 && (TGT_AT(i)->flags.s16 & 4) == 0)
            Target_Destroyed((uint32_t)i);
        bits = (uint8_t)(bits << 1);
        bit++;
        if (bit == 8) {
            bit = 0;
            p++;
            bits = *p;
        }
    }
}

// FUNCTION: HGSIM 0x10041d67
int __cdecl Net_JoinSession(void)
{
    if ((int8_t)g_netGame->name[0] == 0)
        return 0;
    if (g_netGame->keys == 0)
        return 0;
    g_netSession = g_netGame->session;
    if (g_netSession == 0)
        Error_System(0x14, (const char *)(0));
    /* 1.2: dpSetConnCallback(g_netSession, 0, 0) (HGSIM12 0x10035bca) cleared ANET's incoming-connection callback,
       which the shell never set. The network helpers have no such callback (GNS's connection status callback is
       theirs): nothing to call. */
    /* 1.2: dpNumPlayers(g_netSession) (HGSIM12 0x10035bdd); now the helpers' player table (src/net/hgnet.h H6) */
    g_netPlayerCount = (uint32_t)HgNet_NumPlayers(g_netSession);
    g_netActive = g_netPlayerCount;
    g_netOwnKey = g_netGame->ownKey;
    g_netState = 1;
    g_simTime = (uint32_t)Clock_GameElapsed();
    g_realTime = (uint32_t)Clock_MainElapsed();
    GAMECFG->at009 = 1;
    if (g_netGame->kind == 2)
        g_netResendTicks = 0x2d;
    g_netSetupDone = 0;
    return 1;
}
