#include "../weapon/blast_damage.h"
#include "../data/gameconfig.h"
#include "../data/hudobject.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../world/collide_segment.h"
#include "../util/vec_normalise.h"
#include "hud_draw_12.h"
#include "hud_damage_2.h"
#include "../fx/vec_length.h"
#include "../files/settings_set.h"
#include "../fx/fx_step_2.h"
#include "../util/hudobj_init.h"
#include "../world/poly_contains.h"
#include "hud_layout.h"
#include "../gear/gear_eject.h"
#include "../mission/mercs_load.h"
#include "../input/view_layout.h"
#include "../weapon/damage_part.h"
#include "../world/obj_bounds.h"
#include "render_submit.h"
#include "../libm/hg_math.h"
#include "../crt/hg_winheap.h"
#include "hud_draw_10.h"
#include "hud_draw_3.h"
#include "hudobj_replay_2.h"
#include "../menu/objective_add.h"
#include "../mission/objective_evaluate.h"
#include "../ai/hud_draw.h"
#include "../ai/ai_state_2.h"
#include "hudobj_replay.h"
#include "hud_draw_7.h"
#include "hud_draw_5.h"
#include "hud_draw_14.h"
#include "../view/view.h"
#include "../view/detail.h"
#include "../data/collide.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/readout.h"
#include "../data/renderstate.h"
#include "hudobj.h"
#include "../routines.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/state9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../ai/unit_set_8.h"
#include "cockpit_draw.h"
#include "cockpit_update_2.h"
#include "hud_scale.h"
#include "hudobj_init.h"
#include "../menu/mercs_load.h"
#include "../misc/hudobj.h"
#include "../util/rect_scale_5.h"
#include "../util/vec_length.h"
#include "../view/view_layout.h"
#include "../view/view_switch.h"
#include "../view/view_switch_2.h"
static const float g_shotKMinus180 = -180.0f;  /* (was 0x101112b8) */
static const float g_shotK360B = 360.0f;  /* (was 0x101112b4) */
static const double g_shotK360 = 360.0;  /* (was 0x101112a8) */
static const float g_shotK180 = 180.0f;  /* (was 0x101112b0) */

#define W10_2FMOD hg_fmod

/* The original subtracts in the 53-bit register, tests that value against +-180 and wraps the stored float. */
static float W10_2Wrap(double d53)
{
    float f = (float)d53;

    if (d53 > (double)g_shotK180)
        f = f - g_shotK360B;
    else if (!(d53 >= (double)g_shotKMinus180))
        f = f + g_shotK360B;
    return f;
}

static void W10_2Panels(uint32_t off)
{
    int i;

    for (i = 0; i < 0x1e; i++) {
        HudPtr panel = HUD_PANEL(i);

        switch (off) {      /* the panels' own methods, by name (hudobj.h); `off` is 1.2's position of the method */
        case 0x138:
            if (panel->method138 != 0)
                HudObj_Method138(panel);
            break;
        case 0x13c:
            if (panel->method13c != 0)
                HudObj_Method13c(panel);
            break;
        case 0x140:
            if (panel->method140 != 0)
                HudObj_Method140(panel);
            break;
        case 0x144:
            if (panel->method144 != 0)
                HudObj_Method144(panel);
            break;
        }
    }
}

// FUNCTION: HGSIM 0x1002c1f9
void __cdecl Cockpit_Update(GearPtr obj)
{
    UnitPtr unit = obj->unit;
    float d, e, q, len;
    int replay;

    if (unit->number.u32 != g_playerSelf)
        return;
    Hud_BlinkMessage();
    if (g_hudMap == 0)
        return;
    if (g_hudView.miscFlag != 0)
        View_SetCurrentCamera((void *)g_camera);
    g_hudView.mode = obj->mode.u32;
    if (g_hudView.mode != 2 && (HUD_PANEL(16))->method13c != 0)
        HudObj_Method13c(HUD_PANEL(16));
    if (g_hudView.mode == 5 || g_hudView.mode == 4)
        return;
    if (g_hudMap == 0)
        return;
    g_hudView.unitHeading = (float)W10_2FMOD(W10_2FMOD((double)unit->heading.f32, 360.0) +
                                          g_shotK360, 360.0);
    g_hudView.heading = (float)W10_2FMOD((double)obj->ramp04.value.f32, 360.0);
    q = (float)W10_2FMOD((double)obj->ramp14.value.f32 + (double)unit->at0ec, 360.0);
    d = W10_2Wrap((double)unit->at0e8.f32 - (double)g_hudView.unitHeading);
    e = W10_2Wrap((double)d - (double)g_hudView.heading);
    len = (float)Vec_Length(unit->at0dc.f32 - unit->posX.f32,
                              unit->at0e0.f32 - unit->posY.f32,
                              unit->at0e4.f32 - unit->posZ.f32);
    if (g_collide.viewKey != 0) {
        if (g_hudView.mode == 2)
            Unit_SetTurretAim(obj);
        g_collide.viewKey = 0;
    }
    if (g_keyFlag58 != 0 && g_hudView.mode != 3 && (obj->stateFlags & 4) != 0 && (obj->stateFlags & 8) == 0)
        obj->stateFlags = (uint16_t)(obj->stateFlags | 8);
    g_keyFlag58 = 0;
    Collide_PlayPendingSound(obj);
    replay = GAMECFG->at009 != 0 || g_netActive == 0;
    switch (g_hudView.mode) {
    case 2: {
        union {
            float f;
            uint32_t u;
        } a1, a2, a3, a4, a5, a6;

        if (replay)
            View_SwitchToMap();
        W10_2Panels(0x13c);
        a1.f = g_hudView.unitHeading;
        a2.f = g_hudView.heading;
        a3.f = d;
        a4.f = e;
        a5.f = q;
        a6.f = len;
        Hud_DrawMap(obj, a1.u, a2.u, a3.u, a4.u, a5.u, a6.u);
        break;
    }
    case 1:
        if (replay)
            View_Switches();
        W10_2Panels(0x138);
        break;
    default:
        if (replay)
            View_SwitchTo3();
        W10_2Panels(0x140);
        break;
    }
}

#define W10_2PANEL_CALL(i, off, arg) W10_2PanelCall(HUD_PANEL(i), (off), (uint32_t)(arg))

/* a panel's method +0x10c / +0x11c with one number, by name (hudobj.h); +0x118 / +0x120 / +0x124 take a pointer and
   are called directly */
static void W10_2PanelCall(HudPtr p, uint32_t off, uint32_t arg)
{

    switch (off) {
    case 0x10c:
        HudObj_Method10c(p, arg);
        break;
    case 0x11c:
        HudObj_Method11c(p, arg);
        break;
    }
}

/* The four routines of a panel (+0x13c, +0x144, +0x138, +0x140), its kind +0xc and the mode of its +0x11c. */
static void W10_2PanelSet(int i, uint32_t r13c, uint32_t r144, uint32_t r138, uint32_t r140, uint32_t kind,
                          uint32_t mode)
{
    (HUD_PANEL(i))->method13c = r13c;
    (HUD_PANEL(i))->method144 = r144;
    (HUD_PANEL(i))->method138 = r138;
    (HUD_PANEL(i))->method140 = r140;
    (HUD_PANEL(i))->view.u32 = kind;
    W10_2PANEL_CALL(i, 0x11c, mode);
}

// FUNCTION: HGSIM 0x1002bca0
void __cdecl Cockpit_Setup(void)
{
    GearPtr widgets = g_units[g_playerSelf]->gearRec;
    int32_t scaled;
    ScreenPoint v;
    int i;

    for (i = 0; i < 30; i++)
        g_cockpit.shown[i] = 1;
    g_cockpit.shown[20] = 0;
    g_cockpit.shown[21] = 0;
    g_cockpit.shown[22] = 0;
    g_cockpit.shown[23] = 0;
    g_cockpit.shown[26] = 0;
    g_cockpit.shown[2] = 0;
    if (GAMECFG->at009 == 0 && g_netActive != 0)
        g_cockpit.shown[11] = 0;
    for (i = 0; i < 30; i++) {
        g_hudPanels[i] = (HudPtr)Hg_HeapAlloc(g_heapCurrent, 1, sizeof(HudObject));
        HudObj_Init(HUD_PANEL(i));
        W10_2PANEL_CALL(i, 0x10c, g_cockpit.call10c[i]);
        HudObj_Method118(HUD_PANEL(i), &g_panelRects2[i]);
        HudObj_Method120(HUD_PANEL(i), &g_cockpit.scaled[i]);
        HudObj_Method124(HUD_PANEL(i), g_cockpit.call124[i]);
        W10_2PANEL_CALL(i, 0x11c, 0);
        if (g_cockpit.shown[i] != 0)
            HudObj_Method130(HUD_PANEL(i));
        else
            HudObj_Method134(HUD_PANEL(i));
    }
    Cockpit_DrawWidgets((const void *)(uintptr_t)widgets);
    W10_2PanelSet(18, RT_Hud_DrawViewPane, RT_HudObj_ReplayIf, RT_Hud_DrawPaneRect, RT_Hud_DrawPanelFrame, 6,
                  9);
    W10_2PanelSet(1, RT_Hud_DrawViewPane, RT_HudObj_ReplayIf, RT_Hud_DrawPaneRect, RT_Hud_DrawPanelFrame, 3, 1);
    (HUD_PANEL(11))->method13c = RT_Hud_DrawTargetView;
    (HUD_PANEL(11))->method144 = RT_HudObj_Replay;
    (HUD_PANEL(12))->method13c = RT_Hud_DrawTargetPane;
    (HUD_PANEL(11))->method138 = RT_Hud_DrawRange;
    (HUD_PANEL(11))->method140 = RT_Hud_DrawRangeAlt;
    (HUD_PANEL(11))->view.u32 = 7;
    W10_2PANEL_CALL(11, 0x11c, 8);
    (HUD_PANEL(13))->method13c = RT_Hud_DrawObjectivesScreen;
    (HUD_PANEL(14))->method13c = RT_Hud_DrawSidePanel;
    (HUD_PANEL(16))->method13c = RT_Hud_DrawMessageBlock;
    (HUD_PANEL(17))->method13c = RT_Hud_DrawStatusText;
    (HUD_PANEL(19))->method13c = RT_Hud_DrawAlarm;
    (HUD_PANEL(25))->method13c = RT_Hud_DrawScore;
    Hud_LayoutAll();
    g_widgetsLeft = &widgets->at524[0];
    g_hudLayout.widgetsRight = &widgets->ramp04.value.f32;
    Mercs_Load();
    Hud_ScaleAnchors();
    if (GAMECFG->at009 != 0 || g_netActive == 0)
        View_LayoutAll();
    g_radarImage.block = (void *)Hg_HeapAlloc(g_heapCurrent, 1, 0xfe01);
    g_radarImage.size = 0x51f;
    /* a whole point: the original's x and, in the stack word after it, y = the same value (a temporary nothing reads
       again); only x is kept. One int here let the y write land on the saved frame pointer (the crash) */
    v.x = (int32_t)g_radarImage.size;
    v.y = (int32_t)g_radarImage.size;
    Rect_ScalePoint(&g_screen.pane, &v, &v);
    g_radarImage.size = (uint32_t)v.x;
    /* (x << 16, sign-extended and shifted 16 more) / 0x320000, the original's idiv */
    scaled = (int32_t)((*(u32a *)&g_screen.centreY) << 16);
    g_panelSlide.speed = (uint32_t)(int32_t)(((int64_t)scaled * 65536) / 0x320000);
}
