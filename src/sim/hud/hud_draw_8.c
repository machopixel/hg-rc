#include "hud_draw_3.h"
#include "../data/gameconfig.h"
#include "../view/screen_types.h"
#include "../data/hudobject.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../fx/shot_unwatch.h"
#include "../misc/fns_1004.h"
#include "../view/camera_mode.h"
#include "../fx/node_set.h"
#include "../world/matrix_to.h"
#include "../net/hud_save.h"
#include "cockpit_update.h"
#include "hudobj_replay_2.h"
#include "cell_for.h"
#include "fx_draw.h"
#include "../world/node_world.h"
#include "../files/hud_draw.h"
#include "hud_draw.h"
#include "../ai/ai_state_2.h"
#include "../world/str_compare.h"
#include "gfx_draw_2.h"
#include "../data/input.h"
#include "../data/renderstate.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/hud9.h"
#include "../crt/str_compare.h"
#include "../gfx/gfx_draw.h"
#include "hud_draw_4.h"
#include "hud_save.h"
#include "../view/state.h"
#include "../view/view_draw.h"
#include "../view/view_render.h"
#include "../weapon/shot_unwatch.h"
#include "../world/node_set_3.h"
static const float g_viewHalfTurn = 180.0f;

/* The HUD library's frame fill (still original). */

/* The player's object (first dword of its record), read again at every use as the original does. */
#define W13_OBJ(rec) (rec)->unit

/* Modes HudObj_ReplayIf does not take over. */
static int W13_OwnMode(int32_t mode)
{
    return mode == 1 || mode == 9 || mode == 10 || mode == 0xc || mode == 0xb || mode == 0xd || mode == 2;
}

/* Renders the camera copy view around the player's node and frees the node again. */
static void W13_Render(HudPtr pane, GearPtr rec, uint32_t *view, GearPtr extra)
{
    Node_UnlinkTree((W13_OBJ(rec))->node);
    View_RenderInset(pane->view.s32, 0x40000000u, (uint8_t *)view, 0, extra);
    Node_RelinkMovedTree((W13_OBJ(rec))->node);
}

// FUNCTION: HGSIM 0x100782a9
void __cdecl Hud_DrawViewPane(HudPtr pane)
{
    uint32_t view[7]; /* camera copy: position, angles, flag (filled by Camera_CopyRecord) */
    uint8_t saved[0x68];
    GearPtr rec;
    void *sel;

    if (pane->shown.s16 == 0 || pane->mode.s32 == 0)
        return;
    pane->viewMode = g_hudView.mode;
    if (pane->word6.s16 == 1 && !W13_OwnMode(pane->mode.s32)) {
        if (g_hudBlink.viewPane != 0) {
            if (Rand_Mod(10) < 7)
                g_hudBlink.viewPane = 0;
            HudObj_ReplayIf(pane);
            return;
        }
        if (Rand_Mod(10) < 3)
            g_hudBlink.viewPane = 1;
    } else if (pane->word6.s16 > 2 && !W13_OwnMode(pane->mode.s32)) {
        HudObj_ReplayIf(pane);
        return;
    }
    rec = UNIT(g_playerSelf)->gearRec;
    switch (pane->mode.u32) {
    case 0:
    case 2:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    case 3:
        Camera_CopyRecord((const uint32_t *)g_camera, view);
        Hud_SavePaneA(saved);
        if (g_hudView.replayOn != 0)
            *(float *)(void *)&view[3] = (float)((double)(W13_OBJ(rec))->at074.f32 + (double)(W13_OBJ(rec))->heading.f32);
        else
            *(float *)(void *)&view[3] = (float)((double)(W13_OBJ(rec))->heading.f32 + (double)g_viewHalfTurn);
        view[4] = 0;
        W13_Render(pane, rec, view, 0);
        if (g_hudView.replayOn != 0)
            Pane_DrawFrame(HUD_PANE(pane), 0x14);
        else
            Hud_DrawPaneShape(pane, 0x14, (void *)(g_strVPRER)); /* "VP_RER" */
        Mem_Move((uint8_t *)&g_renderOptions, saved, sizeof(g_renderOptions));
        break;
    case 4:
        Camera_CopyRecord((const uint32_t *)g_camera, view);
        Hud_SavePaneB(saved);
        Camera_TargetPoint(&view[4], &view[3], &view[5], &view[0], &view[1], &view[2]);
        W13_Render(pane, rec, view, rec);
        Pane_DrawFrame(HUD_PANE(pane), 0x14);
        Mem_Move((uint8_t *)&g_renderOptions, saved, sizeof(g_renderOptions));
        break;
    case 5:
        Camera_CopyRecord((const uint32_t *)g_camera, view);
        Hud_SavePaneA(saved);
        view[0] = (W13_OBJ(rec))->posX.u32;
        view[1] = (W13_OBJ(rec))->posY.u32;
        view[2] = (W13_OBJ(rec))->posZ.u32;
        view[4] = 0x42b40000u; /* 90.0f */
        view[5] = 0;
        W13_Render(pane, rec, view, 0);
        Hud_DrawPaneShape(pane, 0x14, (void *)(g_strVPDWN)); /* "VP_DWN" */
        Mem_Move((uint8_t *)&g_renderOptions, saved, sizeof(g_renderOptions));
        break;
    case 6:
        if (GAMECFG->at009 != 0) {
            View_DrawMap(HUD_PANE(pane));
            Pane_DrawFrame(HUD_PANE(pane), 0x14);
        }
        break;
    case 7:
        sel = Shot_UnwatchMissile();
        if (sel == 0) {
            Shot_WatchMissile();
            sel = Shot_UnwatchMissile();
        }
        if (sel == 0) {
            Gfx_FillPane(HUD_PANE(pane), 0);
        } else {
            Hud_SavePaneA(saved);
            U32(sel, 0x10) = 0;
            View_RenderInset(pane->view.s32, 0x40000000u, (uint8_t *)sel, 0, 0);
            Mem_Move((uint8_t *)&g_renderOptions, saved, sizeof(g_renderOptions));
        }
        Hud_DrawPaneShape(pane, 0x14, (void *)(g_strVPWPN)); /* "VP_WPN" */
        break;
    case 8:
        Hud_DrawTargetView(pane);
        break;
    case 9:
        Hud_DrawSpeed(pane);
        break;
    default:
        Hud_DrawDamage();
        break;
    }
}
