#include <string.h>
#include "../data/animpair.h"
#include "../data/gameconfig.h"
#include "../input/view_layout.h"
#include "../ai/ai_defs.h"
#include "view.h"
#include "../hud/pane_in.h"
#include "../data/effects.h"
#include "../data/views.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/records10.h"
#include "../util/rect_scale_3.h"
#include "view_layout.h"


static void ScaleChild(int mode, ScreenRect *rect, const ScreenRect *area)
{
    rect->image = &g_screen.rect;
    if (mode == 4) {
        Rect_ScaleForPane(rect, g_camera->aspect.f32);
        View_CenterRect(((uint8_t *)&g_screen.rect), rect, rect);
    } else {
        Rect_ScaleToRect(area, rect, rect);
    }
}

// FUNCTION: HGSIM 0x100996c0
void __cdecl View_LayoutMode(int mode, void *view)
{
    ViewLayout *v = (ViewLayout *)view;
    ScreenRect *rect;
    AnimPair *child;
    int i;

    if (view == 0)
        return;
    rect = &v->pane->rect;
    g_gameMode = (int32_t)(u32a)((uint32_t)mode);
    if (g_gameMode == 1) {
        *rect = g_panelRects2[0];
    } else {
        rect->image = &g_screen.rect;
        View_ScaleRect(((uint8_t *)&g_screen.rect), rect, rect);
    }
    if (mode == 1) {
        g_panelRects2[0] = *rect;
    }
    g_viewRects[v->valueCount] = *rect;
    for (i = 0; i < 3; i++)
        Rect_ScalePoint(&v->pane->rect, &v->points[i], &v->points[i]);
    child = v->pair;
    if (child != 0) {
        const AnimPairSetup *table = child->setup;
        ScreenRect *r = table->rectA;

        ScaleChild(mode, r, rect);
        r = table->rectB;
        ScaleChild(mode, r, rect);
        r = table->out;
        r->image = &g_screen.rect;
    }
    /* the four routine numbers +0x7c..+0x88 stay numbers (viewcalls.h; the original put the table 0x1014bf08's
       routine addresses in their place here) */
    View_Zoom(0);
}

// FUNCTION: HGSIM 0x10099928
void __cdecl View_LayoutAll(void)
{
    int i;
    ScreenPoint *point;

    for (i = 0; i < 6; i++)
        View_LayoutMode(i, g_viewModeLayouts[i]);
    g_gameMode = (int32_t)(u32a)(0);
    g_modeRequest = (int32_t)(u32a)(1);
    g_viewModes.previous = 0;
    point = &g_layoutPointsAt->point;
    Rect_ScalePoint(&g_screen.pane, point, point);
    g_depthRange = (int32_t)((uint32_t)g_depthFar - g_depthOffset);
}

// FUNCTION: HGSIM 0x1009b3a1
void __cdecl View_Zoom(int mode)
{
    ViewLayout *view = g_viewModeLayouts[((u32a)g_gameMode)];
    int32_t quotient;

    if (view == 0)
        return;
    if (GAMECFG->at009 == 0)
        return;
    if (g_gameMode == 4)
        return;
    if (mode == 0) {
        view->zoom = view->zoomDefault;
    } else if (mode == 1) {
        view->zoom = view->zoom / 2;
        if (view->zoom < view->zoomMin)
            view->zoom = view->zoomMax;
    } else if (mode == 2) {
        view->zoom = (int32_t)((uint32_t)view->zoom << 1);
        if (view->zoom > view->zoomMax)
            view->zoom = view->zoomMin;
    }
    quotient = view->zoomDefault / view->zoom;
    {
        float ratio = (float)quotient;

        memcpy(&view->zoomRatioBits, &ratio, sizeof ratio);
    }
}
