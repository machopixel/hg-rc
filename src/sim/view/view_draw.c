#include "../hud/fx_draw.h"
#include "../data/animpair.h"
#include "screen_types.h"
#include "../data/hudobject.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../fx/fx_step.h"
#include "../misc/fns_1004.h"
#include "../debug/debug_print.h"
#include "../hud/camera_pop.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "view.h"
#include "../render/render_clip_2.h"
#include "obj_scene.h"
#include "../hud/hud_draw_5.h"
#include "../misc/filerec_copy.h"
#include "../hud/screen_state.h"
#include "../hud/hud_draw_13.h"
#include "../weapon/fx_new.h"
#include "../fx/palette_load.h"
#include "../hud/gfx_draw_2.h"
#include "detail.h"
#include "../data/effects.h"
#include "../data/views.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "../hud/viewcalls.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../gear/animplayer_play.h"
#include "../gfx/gfx_draw.h"
#include "../hud/hud_colour.h"
#include "../hud/hud_draw_25.h"
#include "../menu/screen_state.h"
#include "../misc/viewcalls.h"
#include "../render/palette_load_2.h"
#include "../render/render_draw_6.h"
#include "camera_pop.h"
#include "state.h"
#include "view_draw.h"
#include "view_switch_3.h"
#include "../world/world_draw.h"


typedef int(__cdecl *W8xDriverFn)(void);
typedef void(__cdecl *W8xViewEndFn)(uint32_t pane, uint32_t value);

// FUNCTION: HGSIM 0x10099c36
void __cdecl View_Draw(void)
{
    View_SwitchMode();
    if ((HUD_PANEL(0))->word6.s16 != 0)
        View_DrawWithTarget();
    else
        View_DrawCamera();
}

/*
 * The part View_DrawCamera and View_DrawMap share: the pane copied to the view slot, the camera position and
 * heading, the render set-up. Returns the needle angle and the player's record.
 */
static float W8x_ViewSetup(ViewLayout *view, const ScreenRect *pane, UnitPtr *me, int32_t *slotOut)
{
    uint32_t pos[6];
    int32_t slot, mode, n, depth;
    float h, v;

    *me = PTRTAB(g_playerSelf);
    slot = (int32_t)view->valueCount;
    *slotOut = slot;
    g_viewRects[slot] = *pane;
    h = ((*me)->gearRec)->ramp04.value.f32;
    v = (*me)->heading.f32;
    pos[4] = 0x42b40000;
    pos[5] = 0;
    mode = g_gameMode;
    if (mode > 0 && mode <= 2) {
        pos[3] = Bits_OfFloat(v);
    } else if (mode == 4) {
        pos[3] = 0;
        h = (float)((double)h + (double)v);
    } else {
        pos[3] = 0;
        h = Float_OfBits(0);
    }
    if (g_readoutPending == 0) {
        uint32_t a = 0, b = 0, c = 0;
        NodePtr node = (*me)->at04c;

        if (node != 0)
            Node_GetPosition(NPTR(node), &a, &b, &c);
        pos[0] = a;
        pos[2] = c;
    } else {
        pos[0] = *(u32a *)&g_camera->x;
        pos[2] = *(u32a *)&g_camera->z;
    }
    n = view->zoom;
    pos[1] = Bits_OfFloat((float)n);
    depth = (int32_t)g_depthOffset < 0 ? (int32_t)((uint32_t)n - g_depthOffset) : n;
    Camera_PushOverride(pos, slot, n, depth);
    return h;
}

/* The display routines of the scene pass and the level-of-detail update between the two state switches. */
static void W8x_SceneSetup(void)
{
    int s;

    g_renderOptions.objectFilter = OBJECT_FILTER_MAP;
    g_renderOptions.polyEmit = POLY_EMIT_MAP;
    g_renderOptions.polyDriver = POLY_DRIVER_MAP;
    s = Camera_Mode();
    Camera_SetMode(6);
    View_UpdateGearLods();
    Camera_SetMode(s);
}

// FUNCTION: HGSIM 0x10099c59
void __cdecl View_DrawCamera(void)
{
    ViewLayout *view;
    ScreenRect *pane;
    UnitPtr me;
    int32_t slot;
    float h;

    if (((u32a)g_gameMode) == 0)
        return;
    view = g_viewModeLayouts[((u32a)g_gameMode)];
    if (view == 0)
        return;
    pane = &view->pane->rect;
    g_radarPane = 0;
    h = W8x_ViewSetup(view, pane, &me, &slot);
    if (((u32a)g_gameMode) == 4) {
        W8x_SceneSetup();
        World_DrawCells(0);
        if (g_window.active != 0)
            Display_Ask();
        g_linesAccelerated = 0;
    }
    if (((u32a)g_gameMode) != 4 || (me->flags.s16 & 0x16) == 0)
        Hud_DrawCompassNeedles(view, h);
    Hud_DrawNavLabel(view);
    Camera_PopOverride();
    if (View_HasRoutine(view->routines[0]))
        View_End(view->routines[0], pane, view->settings[12]);
    if (g_viewModes.display == 4 && (((u32a)g_gameMode) != 4 || (int32_t)g_viewBlink.state <= 1))
        Hud_DrawReadout(view);
}

// FUNCTION: HGSIM 0x10099ef3
void __cdecl View_DrawMap(ScreenRect *pane)
{
    UnitPtr me;
    ViewLayout *view;
    uint32_t saved = ((u32a)g_gameMode);
    int32_t slot;
    float h;

    g_gameMode = (int32_t)(u32a)(4);
    view = g_viewModeLayouts[((u32a)g_gameMode)];
    if (view == 0)
        return;
    g_radarPane = pane;
    h = W8x_ViewSetup(view, pane, &me, &slot);
    if (((u32a)g_gameMode) == 4) {
        W8x_SceneSetup();
        Gfx_FillPane(pane, g_groundColour);
        World_DrawCells(0);
    }
    if (((u32a)g_gameMode) != 4 || (me->flags.s16 & 0x16) == 0)
        Hud_DrawNeedles(pane, view, h);
    Hud_DrawNavLabel(view);
    Camera_PopOverride();
    g_gameMode = (int32_t)(u32a)(saved);
    g_radarPane = 0;
}

// FUNCTION: HGSIM 0x1009ba57
void __cdecl View_BlinkTick(void)
{
    ViewLayout *view;
    AnimPair *d;
    int32_t r;

    view = g_viewModeLayouts[((u32a)g_gameMode)];
    if (view == 0)
        return;
    d = view->pair;
    if (d == 0)
        return;
    if (Screen_State(5) != 0 || g_viewBlink.readoutHold != 0) {
        g_viewBlink.readoutHold = 0;
        View_DrawCamera();
        return;
    }
    switch (g_viewBlink.state) {
    case 0:
        r = Rand_Mod(d->setup->duration);
        g_viewBlink.start = g_simTime + (uint32_t)r;
        g_viewBlink.state = 1;
        /* fall through */
    case 1:
        if (((s32a)g_simTime) < (int32_t)g_viewBlink.start) {
            View_DrawCamera();
            return;
        }
        g_viewBlink.state = 2;
        r = Rand_Mod(d->setup->duration);
        g_viewBlink.end = g_simTime + (uint32_t)r;
        Pair_Start(d);
        /* fall through */
    case 2:
        g_hudMap = 0;
        r = Rand_Mod((int)((uint32_t)d->setup->duration - g_frameTime - 1));
        d->state->time = (uint32_t)r;   /* the pane pair (data/animpair.h) */
        Hud_ColourBlock(1, view, d, 1);
        if (((s32a)g_simTime) > (int32_t)g_viewBlink.end)
            g_viewBlink.state = 0;
        break;
    default:
        break;
    }
}

// FUNCTION: HGSIM 0x1009bba2
void __cdecl View_DrawWithTarget(void)
{
    ViewLayout *view;
    uint32_t target;
    ScreenRect *pane;

    view = g_viewModeLayouts[((u32a)g_gameMode)];
    if (view == 0)
        return;
    if (((u32a)g_gameMode) == 4) {
        View_BlinkTick();
        return;
    }
    target = (uint32_t)view->list[2];
    if (target == 0xffffffffu) {
        View_DrawCamera();
        return;
    }
    if ((HUD_PANEL(0))->word6.s16 == 1) {
        int32_t limit = g_viewBlink.flicker != 0 ? 7 : 3;

        g_viewBlink.flicker = Rand_Mod(10) < limit ? 1 : 0;
    } else if ((HUD_PANEL(0))->word6.s16 == 2) {
        g_viewBlink.flicker = 1;
    }
    View_DrawCamera();
    if (g_viewBlink.flicker != 0) {
        pane = &view->pane->rect;
        AnimPlayer_Play(pane, target, 0, 0);
        if (View_HasRoutine(view->routines[0]))
            View_End(view->routines[0], pane, view->settings[12]);
    }
}
