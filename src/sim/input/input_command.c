#include "input_command.h"
#include "../data/matchstats.h"
#include "../render/render_modes.h"
#include "../data/hudobject.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../misc/fns_1004.h"
#include "../view/camera_mode.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../view/view.h"
#include <stdint.h>
#include "../gear/sound_pan.h"
#include "../ai/unit_has.h"
#include "weapon_touch.h"
#include "../sound/menu_set.h"
#include "../misc/debug_unit.h"
#include "../ai/audio_mission.h"
#include "../debug/debug_select.h"
#include "../ai/radio_expire.h"
#include "../fx/shot_unwatch.h"
#include "../files/res_collect.h"
#include "../weapon/obj_box.h"
#include "../misc/menu_key.h"
#include "../hud/hud_draw_9.h"
#include "../gear/flashtext_start.h"
#include "../menu/fns.h"
#include "../net/hud_save.h"
#include "../hud/hud_restore_2.h"
#include "../hud/hudobj_replay_2.h"
#include "../mission/mercs_load.h"
#include "../debug/debug_on.h"
#include "../files/settings_get.h"
#include "../fx/fx_new.h"
#include "../fx/view_request.h"
#include "view_layout.h"
#include "../hud/cache_load.h"
#include "../ai/target_mark.h"
#include "../misc/fns_100d.h"
#include "../files/crt_f.h"
#include "../data/keys.h"
#include "../data/collide.h"
#include "../data/hud.h"
#include "../data/input.h"
#include "../data/netconst.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/readout.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../render/plugin.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/strings10.h"
#include "../ai/group_leader_3.h"
#include "../ai/unit_find.h"
#include "../crt/crt_f_4.h"
#include "../debug/debug_unit.h"
#include "../debug/debug_unit_2.h"
#include "../debug/debug_unit_3.h"
#include "../files/cache_load.h"
#include "../gear/gear_on.h"
#include "../hud/hud_save.h"
#include "../hud/hudobj_next.h"
#include "input_command0c.h"
#include "input_command5c.h"
#include "../menu/menu_set_3.h"
#include "../menu/mercs_load.h"
#include "../menu/screen_toggle.h"
#include "../misc/flashtext_start.h"
#include "../render/sky_set_2.h"
#include "../sound/radio_send.h"
#include "../sound/sound_pan.h"
#include "../view/state.h"
#include "../view/view_cycle.h"
#include "../view/view_is.h"
#include "../view/view_layout.h"
#include "../view/view_request.h"
#include "../weapon/shot_unwatch.h"
#include "../weapon/weapon_set_3.h"
#include "../weapon/weapon_touch.h"
static const char g_strAFXHDWPSE[12] = "AFXHDWPS";  /* AFXHDWPS (was 0x1013b6f4) */
static const char g_strAFXHDWPSD[12] = "AFXHDWPS";  /* AFXHDWPS (was 0x1013b6e8) */
static const char g_strAFXHDWPSC[12] = "AFXHDWPS";  /* AFXHDWPS (was 0x1013b6dc) */

/* sprintf: the messages are used as formats, as the original does. */
typedef void(__cdecl *W14kSoundFn)(uint32_t flags, uint32_t on);

#define W14K_PLAYER() PTRTAB(g_playerSelf)
#define W14K_REPORTS() (((W14K_PLAYER())->flags.u16 & 0x2000) != 0)

/* A message in the label font: sprintf'd into a stack buffer first, as the original does. */
static void W14K_Message(const char *text, int ticks)
{
    /* The original's buffer is 40 bytes; the network message (43 characters) runs 4 bytes past it into a local
     * that path never reads, so an ordinary buffer gives the same result. */
    char buf[64];

    Crt_SPrintf(buf, text);
    Hud_ShowMessage(buf, (g_statusText), ticks, 0x32);
}

static void W14K_Sound(const char *name, int which)
{
    if (W14K_REPORTS())
        Sound_PlayNamedSlot(name, 0, 0, which, 0x32);
}

static void W14K_View(HudPtr const *panel, const char *name)
{
    HudObj_NextMode(*panel);   /* a slot of g_hudPanels */
    W14K_Sound(name, 0);
}

static void W14K_PaneMode(uint32_t mode, const char *name, int which)
{
    HudPtr pane = HUD_PANEL(2);

    pane->mode.u32 = pane->mode.u32 != mode ? mode : 0;
    W14K_Sound(name, which);
}

/* The camera commands work in single player only. */
#define W14K_SOLO(call)                                                                                                \
    do {                                                                                                               \
        if (g_netActive == 0)                                                                                      \
            call;                                                                                                      \
    } while (0)

/* The lance orders 0x5d..0x63 after the target group is picked: none (-1), already busy (bit 1 of +0x1c), or
 * order it: Screen_Toggle(order) in single player, in a network game the group itself for a type-1 unit or, when the
 * player leads (Group_Leader([g_ownSide])), Screen_Toggle(net). */
static void W14K_Order(uint32_t group, const char *none, const char *busy, const char *ok, int order, int net)
{
    if (group == 0xffffffffu) {
        Sound_PlayNamedSlot(none, 0, 0, 0, 0x32);
    } else if ((UNIT(group)->flags.u16 & 2) == 0) {
        Sound_PlayNamedSlot(ok, 0, 0, 0, 0x32);
        if (g_netActive == 0)
            g_panelSlide.order = (uint32_t)Screen_Toggle(order);
        else if (UNIT(group)->driver.u32 == 1)
            g_chatTarget = (int32_t)(u32a)(group);
        else if ((uint32_t)Group_Leader((int)g_ownSide) == g_playerSelf)
            g_panelSlide.order = (uint32_t)Screen_Toggle(net);
    } else {
        Sound_PlayNamedSlot(busy, 0, 0, 0, 0x32);
    }
}

/* Orders 0x5e..0x63: group n in single player; in a network game group n (net order a) while the player has fewer
 * than n groups, else group n - 1 (net order b). */
static void W14K_LanceOrder(GearPtr unit, int n, int order, int a, int b, const char *none, const char *busy, const char *ok)
{
    uint32_t group;
    int net = 0;

    if (unit->noShotCount != 0)
        return;
    if (g_netActive == 0) {
        group = (uint32_t)Unit_FindBySlot(n);
    } else if (Unit_IdOf(g_playerSelf) < n) {
        group = (uint32_t)Unit_FindBySlot(n);
        net = a;
    } else {
        group = (uint32_t)Unit_FindBySlot(n - 1);
        net = b;
    }
    W14K_Order(group, none, busy, ok, order, net);
}

/* Cycles a 0 / 1 / 2 state (2 only in a network game) while the map [0x10144fa0] is shown. */
static void W14K_Cycle(uint32_t *state)
{
    g_chatTarget = (int32_t)(u32a)(0xfffffffeu);
    if (g_hudMap == 0)
        return;
    if (*state == 0)
        *state = 1;
    else if (*state == 1)
        *state = g_netActive == 0 ? 0 : 2;
    else if (*state == 2)
        *state = 0;
}

// FUNCTION: HGSIM 0x1004954e
void __cdecl Input_Command(uint32_t cmd)
{
    int32_t throttle = -1;
    GearPtr unit = (W14K_PLAYER())->gearRec;
    uint32_t group;
    int net = 0;

    if (g_netActive != 0 && (g_netSetupFlags & 1) == 0 && cmd != 0x76 && cmd != 0x4b && cmd != 0x4c) {
        W14K_Message(g_text.waitingForPlayersFunctionDeactivated, 0x16a);
        return;
    }
    switch (cmd) {
    case 0:
        break;
    case 1:
        g_playerControls.torsoTiltReset = 1;
        g_playerControls.torsoPanReset = 1;
        g_playerControls.pilotTiltReset = 1;
        g_playerControls.pilotPanReset = 1;
        g_playerControls.eyepointTiltReset = 1;
        g_playerControls.eyepointPanReset = 1;
        break;
    case 2:
        W14K_View(&g_hudPanels[2], (const char *)g_strAFXHDWPSH);
        break;
    case 3:
        W14K_View(&g_hudPanels[11], (const char *)g_strAFXHDWPSG);
        break;
    case 4:
        HudObj_NextMode(HUD_PANEL(27));
        if (W14K_REPORTS())
            break;
        /* without the report bit the original goes on into command 5 */
        /* fall through */
    case 5:
        W14K_View(&g_hudPanels[28], (const char *)g_strAFXHDWPSC);
        break;
    case 6:
        W14K_View(&g_hudPanels[29], (const char *)g_strAFXHDWPSD);
        break;
    case 7:
        W14K_View(&g_hudPanels[22], (const char *)g_strAFXHDWPSF);
        break;
    case 8:
        W14K_View(&g_hudPanels[18], (const char *)g_strAFXHDWPSE);
        break;
    case 9:
        Hud_SetMapPanels();
        break;
    case 10:
        Mercs_Save();
        g_hudMap = 2;
        Hud_ShowMessage(g_text.savingHudConfiguration, 0, 0x21f, 0x32);
        break;
    case 0xb:
        g_hudMapToggle = g_hudMapToggle == 0;
        W14K_Sound((const char *)g_strAFXHDWPSJ, 0);
        break;
    case 0xc:
        Input_Command0cNone();
        W14K_Sound((const char *)g_strAFXHDWPSI, 0);
        break;
    case 0xd:
        W14K_PaneMode(2, (const char *)g_strAFXHDWPSK, 1);
        break;
    case 0xe:
        W14K_PaneMode(3, (const char *)g_strAFXHDWPSL, 2);
        break;
    case 0xf:
        W14K_PaneMode(5, (const char *)g_strAFXHDWPSM, 3);
        break;
    case 0x10:
        W14K_PaneMode(7, (const char *)g_strAFXHDWPSN, 4);
        break;
    case 0x11:
        (HUD_PANEL(2))->mode.u32 = (HUD_PANEL(2))->mode.u32 != 1;
        W14K_Sound((const char *)g_strAFXHDWPSO, 6);
        break;
    case 0x12:
        g_rangeInMetres ^= 1;
        W14K_Sound((const char *)g_strAFXHDWPSP, 7);
        break;
    case 0x13:
        g_pluginShown = g_pluginShown == 0;
        break;
    case 0x14:
        if (((W14K_PLAYER())->flags.u16 & 2) == 0) {
            if (Camera_Mode() == 0 && View_IsMap() == 0) {
                Camera_SetMode(1);
                Camera_StepTarget(0, 1);
            } else {
                View_RequestNextIf4();
                Camera_SetMode(0);
                g_playerControls.pilotTiltReset = 1;
                g_playerControls.pilotPanReset = 1;
                g_playerControls.zoomFactorReset = 1;
            }
        }
        break;
    case 0x19:
        W14K_SOLO(Menu_SetSlotMode(0));
        break;
    case 0x1a:
        W14K_SOLO(Menu_SetSlotMode(1));
        break;
    case 0x1b:
        W14K_SOLO(Menu_SetSlotMode(2));
        break;
    case 0x1c:
        W14K_SOLO(Debug_UnitMode2());
        break;
    case 0x1d:
        W14K_SOLO(Debug_UnitMode4());
        break;
    case 0x1e:
    case 0x22:
        W14K_SOLO(Debug_UnitMode3());
        break;
    case 0x1f:
        W14K_SOLO(Debug_UnitMode1());
        break;
    case 0x20:
        W14K_SOLO(Debug_UnitMode6());
        break;
    case 0x21:
        W14K_SOLO(Debug_UnitMode5());
        break;
    case 0x23:
        W14K_SOLO(Debug_SelectSlot4b());
        break;
    case 0x24:
        W14K_SOLO(Debug_SelectSlot4());
        break;
    case 0x25:
        if (Shot_WatchMissile() != 0)
            Camera_SetMode(3);
        break;
    case 0x28:
        g_keyFlag28 = 1;
        break;
    case 0x29:
        g_playerControls.standup = 1;
        break;
    case 0x2a:
        g_namesOnly = g_namesOnly == 0;
        break;
    case 0x2b:
        if (((u32a)g_gameMode) != 4) {
            g_hudMap = (uint32_t)(s32a)((int32_t)(g_hudMap + 1) % 3);
            if (g_hudMap == 1) {
                Hud_SetMapPanels();
                Hud_SavePanelModes();
            } else if (g_hudMap == 2 && Hud_RestorePanels() == 0) {
                g_hudMap = 0;
            }
            g_panelSlide.state = 0;
            W14K_Sound((const char *)g_strAFXHDWPSQ, 8);
        }
        break;
    case 0x2c:
        g_key2cPressed = 1;
        break;
    case 0x2f:
        g_playerControls.zoomFactorReset = 1;
        break;
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3a:
    case 0x3b:
        throttle = (int32_t)cmd - 0x32;
        break;
    case 0x3c:
        g_playerControls.advanceGamething = 1;
        break;
    case 0x3d:
        g_playerControls.previousGamething = 1;
        break;
    case 0x3e:
        g_playerControls.resetGamething = 1;
        break;
    case 0x3f:
        Target_MarkCurrent();
        break;
    case 0x40:
        g_playerControls.advanceNav = 1;
        break;
    case 0x41:
        g_playerControls.previousNav = 1;
        break;
    case 0x42:
        g_playerControls.resetNav = 1;
        break;
    case 0x43:
        g_playerControls.advanceGamepiece = 1;
        break;
    case 0x44:
        g_playerControls.previousGamepiece = 1;
        break;
    case 0x45:
        g_playerControls.resetGamepiece = 1;
        break;
    case 0x46:
        View_CycleMode();
        break;
    case 0x47:
        View_Zoom(1);
        break;
    case 0x48:
        View_Zoom(2);
        break;
    case 0x49:
        View_Zoom(0);
        break;
    case 0x4a:
        if (unit->atbb3 == 0)
            FlashText_Start(2);
        else
            View_RequestNext();
        break;
    case 0x4b:
        Screen_Request(5);
        break;
    case 0x4c:
        Screen_Toggle(6);
        break;
    case 0x53:
        g_hudMap = 0;
        Sound_PlayNamedSlot(g_soundAfxhdwps, 0, 0, 0, 0x32);
        STATS->at13a = 1;
        break;
    case 0x54:
        if (W14K_REPORTS()) {
            if (g_autoEject == 0) {
                g_autoEject = 1;
                W14K_Message(g_text.automaticEjectionOn, 0x16a);
            } else {
                g_autoEject = 0;
                W14K_Message(g_text.automaticEjectionOff, 0x16a);
            }
        }
        break;
    case 0x55:
        g_mechKind = unit->mode.u32 == 3 ? 1 : 0xffffffffu;
        break;
    case 0x56:
        if (unit->mode.u32 != 7)
            g_mechKind = unit->mode.u32 == 3 ? 1 : 0xffffffffu;
        break;
    case 0x57:
        g_playerControls.toggle59 = (uint8_t)(1 - (g_playerControls.toggle59 != 0));
        break;
    case 0x58:
        g_keyFlag58 = 1;
        break;
    case 0x59:
        W14K_Cycle(&g_panelSlide.state);
        break;
    case 0x5a:
        W14K_Cycle((&g_sidePanelMode));
        break;
    case 0x5b:
        g_playerControls.skate ^= 1;
        break;
    case 0x5c:
        Input_Command5cNone();
        break;
    case 0x5d:
        if (unit->noShotCount == 0) {
            if (g_netActive == 0) {
                group = (uint32_t)Unit_FindBySlot(1);
            } else {
                net = 1;
                group = (uint32_t)Unit_FindBySlot(0) == g_playerSelf;
                if (group != 0)
                    group = (uint32_t)Unit_FindBySlot(1);
            }
            W14K_Order(group, (const char *)g_strAFXHDWPSR, (const char *)g_strAFXHDWPSS, (const char *)g_strAFXHDMSB, 1, net);
        }
        break;
    case 0x5e:
        W14K_LanceOrder(unit, 2, 2, 2, 1, (const char *)g_strAFXHDWPST, (const char *)g_strAFXHDWPSU, (const char *)g_strAFXHDMSBB);
        break;
    case 0x5f:
        if (unit->noShotCount == 0) {
            Sound_PlayNamedSlot(g_soundAfxhdmsb, 0, 0, 0, 0x32);
            if (g_netActive == 0)
                g_panelSlide.order = (uint32_t)Screen_Toggle(3);
            else
                g_chatTarget = (int32_t)(u32a)(0xffffffffu);
        }
        break;
    case 0x60:
        W14K_LanceOrder(unit, 3, 7, 7, 2, (const char *)g_strAFXHDWPSV, (const char *)g_strAFXHDWPSW, (const char *)g_strAFXHDMSBC);
        break;
    case 0x61:
        W14K_LanceOrder(unit, 4, 8, 8, 7, (const char *)g_strAFXHDWPSX, (const char *)g_strAFXHDWPSY, (const char *)g_strAFXHDMSBD);
        break;
    case 0x62:
        W14K_LanceOrder(unit, 5, 9, 9, 8, (const char *)g_strAFXHDWPSZ, (const char *)g_strAFXHDWPS_27, (const char *)g_strAFXHDMSBE);
        break;
    case 0x63:
        W14K_LanceOrder(unit, 6, 10, 10, 9, (const char *)g_strAFXHDWPS_28, (const char *)g_strAFXHDWPS_29, (const char *)g_strAFXHDMSBF);
        break;
    case 0x64:
        break;
    case 0x65:
        g_playerControls.autopilot = 1;
        break;
    case 0x66:
        g_playerControls.toggleGroupFire = 1;
        break;
    case 0x67:
        g_playerControls.fireAllWeapons = 1;
        break;
    case 0x68:
        g_playerControls.advanceTarget = 1;
        break;
    case 0x69:
        g_playerControls.previousTarget = 1;
        break;
    case 0x6a:
        g_playerControls.resetTarget = 1;
        break;
    case 0x6c:
        g_playerControls.nearestEnemy = 1;
        break;
    case 0x6d:
        g_playerControls.targetFriendly = 1;
        break;
    case 0x6e:
        g_playerControls.previousFriendly = 1;
        break;
    case 0x6f:
        g_playerControls.targetReticle = 1;
        break;
    case 0x70:
        g_playerControls.targetLastShot = 1;
        break;
    case 0x71:
        g_playerControls.nextObjective = 1;
        break;
    case 0x72:
        g_collide.viewKey = 1;
        break;
    case 0x74:
        g_playerControls.selfDestruct = 1;
        break;
    case 0x75:
        g_debugOverlay = 1;
        break;
    case 0x76:
        g_quitRequested = 1;
        g_quitCount += 2;
        break;
    case 0x78:
        g_screenshotRequest = 1;
        break;
    case 0x89:
        Gear_OnPartEvent(0xfffffffeu, (W14K_PLAYER())->gearRec, 5);
        break;
    case 0x8a:
        Gear_OnPartEvent(0xfffffffeu, (W14K_PLAYER())->gearRec, 6);
        break;
    case 0xb0:
        if (g_keyB0Allowed != 0) {
            g_timerFast = g_timerFast == 0;
            if (g_timerFast == 0)
                W14K_Message(g_text.timeCompressionDisabled, 0x16a);
            else
                W14K_Message(g_text.timeCompressionEnabled, 0xb50);
        }
        break;
    case 0xb5:
        Weapon_SetGroupOfSelected(0);
        break;
    case 0xb6:
        Weapon_SetGroupOfSelected(1);
        break;
    case 0xb7:
        Weapon_SetGroupOfSelected(2);
        break;
    case 0xb8:
        g_playerControls.weaponCycleGroup = 1;
        break;
    case 0xb9:
        g_playerControls.weaponFireGroup = 1;
        break;
    case 0xba:
        g_playerControls.weaponFireGroup1 = 1;
        break;
    case 0xbb:
        g_playerControls.weaponFireGroup2 = 1;
        break;
    case 0xbc:
        g_playerControls.weaponFireGroup3 = 1;
        break;
    case 0xc4:
        if (unit->atbab == 0)
            FlashText_Start(0);
        else
            Sky_SetNight(0, g_entryBlock.word == 0);
        break;
    case 0xc5:
        if (unit->atbaf == 0) {
            FlashText_Start(1);
        } else if (g_renderOptions.drawMode == 1 || !W14K_REPORTS()) {
            /*
             * 1.2 (0x1003b3ba): the renderer's fog state as (1, 0x200000), 1.0's code 2 (1.0 passed (0x200000, 1),
             * a code its renderers reject), and in its 3DFX / PowerVR mode state 0xe (1.0's 0xf) on.
             */
            if (g_fogSwitch != 0)
                SetState(RENDER_STATE_FOG, 0x200000);
            g_renderOptions.drawMode = 0;
            SetState(RENDER_STATE_LAST_GROUP, 1);
        } else {
            g_renderOptions.drawMode = 1;
            g_renderOptions.viewMode = 0;
            Radio_SendOrder(1, 1);
            SetState(RENDER_STATE_FOG, 0);
            SetState(RENDER_STATE_LAST_GROUP, 0);
        }
        break;
    case 0xc6:
        Weapon_TouchSlots();
        break;
    case 0xc7:
        Weapon_SetGroupOfSelected(3);
        break;
    case 0xc9:
        Weapon_SetGroupOfSelected(4);
        break;
    case 0xcb:
        g_playerControls.weaponFireGroup = 1;
        g_playerControls.weaponCycleGroup = 1;
        break;
    case 0xcc:
        Cache_WriteLog(g_cacheLogName);
        break;
    default:
        if (g_monoPresent != 0)
            Debug_OnKey(cmd & 0xffff);
        break;
    }
    if (throttle != -1) {
        g_playerControls.throttle = (float)((double)throttle * (double)g_net0Point00173611);
        g_playerControls.throttleSet = 1;
    }
}
