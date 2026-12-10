#include <stdint.h>
#include "../data/gameconfig.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../misc/fns_1004.h"
#include "../net/net_send.h"
#include "../view/camera_mode.h"
#include "../input/input_command.h"
#include "../util/access.h"
#include "../view/view.h"
#include "../net/hud_save.h"
#include "../ai/radio_expire.h"
#include "../misc/menu_key.h"
#include "input_key.h"
#include "../hud/hud_draw_9.h"
#include "fns.h"
#include "../hud/hud_restore_2.h"
#include "../misc/filerec_copy.h"
#include "../files/crt_f.h"
#include "../net/gear_respawn.h"
#include "../data/input.h"
#include "../data/netgame.h"
#include "../data/views.h"
#include "../data/menu.h"
#include "../data/renderstate.h"
#include "../data/texts.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
#include "../debug/cheat_on.h"
#include "../gear/animplayer_play.h"
#include "../gear/gear_on.h"
#include "../gear/gear_respawn.h"
#include "../hud/hud_save.h"
#include "../hud/hudobj_next.h"
#include "../input/input_key.h"
#include "menu_mission.h"
#include "../render/sky_set_2.h"
#include "../sound/radio_expire.h"
#include "../view/state.h"
#include "../view/view_reset_2.h"
static const char g_fmtBASE6X7[8] = "BASE6X7";  /* BASE6X7 (was 0x1013b6d4) */

/* still original: the key test 0x10048c84, the C library's sprintf, the respawn 0x1009d200 (left out of the
   conversion; reads uninitialised stack) */

#define W35_SELF() g_playerSelf
/* the player record's +0x168 points at the byte that counts the continues left */
#define W35_LIVES() (*UNIT(W35_SELF())->at168)

static void W35_Quit(void)
{
    g_quitRequested = 1;
    g_quitCount = 0x29a;
}

/* the player's gear stops (+0xc3d = 0) and its record goes to state 2 */
static void W35_Stop(void)
{
    GearPtr unit = UNIT(W35_SELF())->gearRec;

    unit->noShotCount = 0;
    Gear_OnPartEvent((uint32_t)(int32_t)(int16_t)(unit->unit)->effectNumber.u32, unit, 2);
}

// FUNCTION: HGSIM 0x10048f02
void __cdecl Menu_MissionFrame(uint32_t a, uint32_t b, uint32_t c)
{
    char text[0x20];
    uint16_t key;

    (void)a, (void)b, (void)c;
    if (g_simRunning != 0)
        return;
    if (((int32_t)g_endFadeTick) > 0 && ((s32a)g_simTime) > ((int32_t)g_endFadeTick)) {
        Radio_FreeExpired(1);
        g_endFadeTick = 0;
    }
    if (g_endQuitTick == 0 && g_endStarted == 0) {
        if (g_gameOver != 0 || g_objectiveEnd != 0) {
            g_respawnState = 0;
            g_endStarted = 1;
            g_endFadeTick = g_simTime + 0x108;
            g_endQuitTick = g_simTime + 0x16a;
            Hud_ShowMessage(g_text.exitingMissionArea, g_statusText, 0x1536,
                         100);
        } else if (g_missionOver != 0) {
            g_chatTarget = (int32_t)(u32a)(0xfffffffeu);
            Camera_StepTarget(0, 1);
            g_renderOptions.drawMode = 0;
            Sky_SetNight(0, 0);
            g_endFadeTick = g_simTime + 0x108;
            if (g_netRole == 0) {
                g_endStarted = 1;
                g_endQuitTick = g_simTime + 0x16a;
                Hud_ShowMessage(g_text.exitingMissionArea, g_statusText,
                             0x1536, 100);
            } else {
                g_endQuitTick = g_simTime + 0x43e;
            }
        }
    } else if (((int32_t)g_endQuitTick) > 0 && ((s32a)g_simTime) > ((int32_t)g_endQuitTick)) {
        g_endStarted = 1;
        if (g_netRole == 0 || g_gameOver != 0 || g_objectiveEnd != 0) {
            W35_Quit();
        } else if (GAMECFG->regenerate == 0 || (GAMECFG->teams != 0 && W35_LIVES() == 0)) {
            /* game over: no continues */
            Hud_SetMapPanels();
            Hud_SavePanelModes();
            g_hudMap = 1;
            g_endQuitTick = 0xffffffffu;
            Hud_ShowMessage(g_text.pressSpacebarToAdvanceViewpoint, g_statusText, 0x58610,
                         100);
            W35_Stop();
            g_respawnState = 1;
            g_regenShown = 1;
        } else {
            Hud_SetMapPanels();
            Hud_SavePanelModes();
            g_hudMap = 1;
            W35_Stop();
            g_endQuitTick = 0;
            g_respawnState = 2;
        }
    }
    if (g_objectiveEnd != 0 && g_respawnState != 0) {
        g_endStarted = 0;
        g_endQuitTick = 0;
    }
    key = (uint16_t)g_playerControls.key;
    if (g_netActive == 0)
        Cheat_OnKey(key);
    if (g_chatTarget != -2 && Chat_HandleKey(key) != 0)
        return;
    key = (uint16_t)Input_KeyByte(key);
    if (key == 0)
        return;
    if (g_endStarted == 0) {
        Input_Command(key);
    } else if (g_netRole == 0 || g_gameOver != 0 || g_objectiveEnd != 0) {
        if (key == 0x76)
            W35_Quit();
    } else if (GAMECFG->regenerate != 0 && g_regenShown == 0) {
        if (key == 0x4b) {
            Screen_Request(5);
        } else if (key == 0x6b) {
            if (g_netRole == 2 && GAMECFG->teams != 0) {
                if (g_respawnPending == 0) {
                    Net_SendToHost((int)W35_SELF());
                    g_respawnPending = 1;
                }
            } else if (GAMECFG->teams != 0 && W35_LIVES() == 0) {
                g_endQuitTick = 0xffffffffu;
                Crt_SPrintf(text, g_text.outOfRegenerationsPressSpacebar);
                Hud_ShowMessage(text, (g_fmtBASE6X7), 0x58610, 100);    /* "BASE6X7" */
                g_respawnState = 1;
                g_regenShown = 1;
            } else {
                /* continue: one life less, the player's gear back */
                if (GAMECFG->teams != 0)
                    W35_LIVES() = (uint8_t)(W35_LIVES() - 1);
                g_renderOptions.drawMode = 0;
                Sky_SetNight(0, 0);
                View_ResetModes12();
                Gear_Respawn(W35_SELF(), 0, 0, 0);
                Camera_SetMode(0);
                g_playerControls.pilotTiltReset = 1;
                g_playerControls.pilotPanReset = 1;
                g_playerControls.zoomFactorReset = 1;
                g_soundSetupDone = 0;
                g_endFadeTick = 0;
                g_respawnState = 0;
                g_endQuitTick = 0;
                g_endStarted = 0;
                g_gameOver = 0;
                g_regenShown = 0;
            }
        } else if (key == 0x76) {
            W35_Quit();
        }
    } else if (g_regenShown != 0) {
        if (key == 0x4b)
            Screen_Request(5);
        else if (key == 0x6b)
            Camera_StepTarget(1, 0);
        else if (key == 0x76)
            W35_Quit();
    }
}
