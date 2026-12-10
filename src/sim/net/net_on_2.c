#include "net_on.h"
#include "../data/units.h"
#include "../misc/fns_1004.h"
#include "net_send.h"
#include <stdint.h>
#include "../util/access.h"
#include "../ai/unit_pick.h"
#include "../misc/fns.h"
#include "../misc/menu_key.h"
#include "hud_save.h"
#include "net_dp.h"
#include "gear_respawn.h"
#include "../fx/node_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../world/str_compare.h"
#include "../files/crt_f.h"
#include "../data/input.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
#include "../crt/str_compare.h"
#include "../gear/gear_respawn.h"
#include "../hud/hud_save.h"
#include "../menu/menu_mission.h"
#include "net_object.h"
#include "../render/sky_set_2.h"
#include "../view/state.h"
#include "../world/node_set_3.h"
#include "../view/view_reset_2.h"
static const char g_netFmtResurrected1[20] = "'%s' resurrected.";  /* "'%s' resurrected." (was 0x1013adcc) */
static const char g_netTextOutOfRegens[80] = "Out of regenerations: Press SPACEBAR to advance viewpoint, or CTRL-Q to exit.";  /* "Out of regenerations: Press SPACEBAR to advance viewpoint, o" (was 0x1013ad7c) */

/* 1.2 (0x1003474e, rewritten): "RG", a player asks the host for a regeneration (unit < 10) or a revival (unit + 10).
   The host answers the sender (1.0: the unit's player), adding 10 when the unit has lives left, which it takes; no
   longer a state-3 unit's controller. The asker, for the host's answer about itself: out of lives (the "Out of
   regenerations" text) or revived; about another: a state-3 unit loses its lives, or comes back ("resurrected").
   1.2 checks the unit and its owner where 1.0 did not, clears the right unit's +0x164 (1.0 a never-set pointer's),
   and calls View_ResetModes12 before the own respawn. */
// FUNCTION: HGSIM 0x10040af8
// FUNCTION: HGSIM12 0x1003474e
void __cdecl Net_OnRegenerate(uint8_t *msg, int who)
{
    uint32_t id = U8(msg, 2);
    uint32_t own = g_playerSelf;
    UnitPtr unit;

    if (g_w34NetOver != 0)
        return;
    if (g_netRole == 1) {
        int32_t index;

        if (id == own)
            return;
        unit = PTRTAB(id);
        if (*unit->at168 != 0) {
            U8(msg, 2) = (uint8_t)(U8(msg, 2) + 10);
            *unit->at168 = (uint8_t)(*unit->at168 - 1);
            unit->at164 = 1;
        }
        Mem_Move(g_netMsgRG, msg, 3);
        index = Net_PlayerOfObject((uint32_t)who);
        Net_DpSend_1007e950(g_netGame->keys[(uint32_t)index], g_netMsgRG, 3, 1);
        return;
    }
    if (who != (int)Net_ObjectOfKey((int16_t)g_netHostKey))
        return;
    if (id == own || id == own + 10) {
        if (g_respawnPending == 0)
            return;
        if (id < 10) {
            unit = PTRTAB(id);
            if (unit == 0 || unit->number.u32 != own)
                return;
            unit->at164 = 0;
            g_respawnPending = 0;
            g_endQuitTick = 0xffffffffu;
            Hud_ShowMessage(g_netTextOutOfRegens, g_statusText, 0x58610, 100);
            g_respawnState = 1;
            g_regenShown = 1;
            *unit->at168 = 0;
        } else {
            unit = PTRTAB(id - 10);
            if (unit == 0 || unit->number.u32 != own)
                return;
            g_renderOptions.drawMode = 0;
            Sky_SetNight(0, 0);
            View_ResetModes12();
            Gear_Respawn((int32_t)own, 0, 0, 0);
            Camera_SetMode(0);
            g_playerControls.pilotTiltReset = 1;
            g_playerControls.pilotPanReset = 1;
            g_playerControls.zoomFactorReset = 1;
            g_soundSetupDone = 0;
            g_endFadeTick = 0;
            g_respawnState = 0;
            g_endQuitTick = 0;
            g_endStarted = 0;
            g_respawnPending = 0;
            unit->at164 = 0;
            g_gameOver = 0;
            g_regenShown = 0;
        }
        return;
    }
    if (id < 10) {
        unit = PTRTAB(id);
        if (unit != 0 && unit->driver.u32 == 3) {
            *unit->at168 = 0;
            unit->at164 = 0;
        }
        return;
    }
    unit = PTRTAB(id - 10);
    if (unit == 0 || unit->driver.u32 != 3 || unit->at164 == 0)
        return;
    {
        char text[0x50];

        Gear_Respawn(unit->number.s32, 0, 0, 0);
        Node_RelinkMovedTree(unit->node);
        Node_RelinkCellsTree(unit->node);
        Node_Update(unit->node);
        unit->flags.u16 = (uint16_t)(unit->flags.u16 & 0xb7ffu);
        Crt_SPrintf(text, g_netFmtResurrected1, (const char *)(uintptr_t)(UADDR(unit, name)));
        Hud_ShowMessage(text, g_statusText, 0x712, 0x50);
        g_net10Mark[unit->number.u32] = 0;
        Net_SendClaim((int)unit->number.u32);
    }
}
