#include "hud_layout.h"
#include "../data/hudobject.h"
#include "fns.h"
#include "../view/view.h"
#include "../util/access.h"
#include "../data/renderstate.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "../util/rect_scale_5.h"


/* Scales the point stored at `at` (in obj) in place, in obj's pane. */
static void ScaleAt(HudPtr obj, uint8_t *at)
{
    Rect_ScalePoint(obj->pane, SCREEN_POINT_AT(at, 0), SCREEN_POINT_AT(at, 0));
}

// FUNCTION: HGSIM 0x10050671
void __cdecl Hud_LayoutGauges(HudPtr obj)
{
    int i;

    obj->at0b4.u32 = 0xa3d;
    obj->at0b8.u32 = 0xccd;
    ScaleAt(obj, HUDADDR(obj, at0b4));
    obj->at0bc.u32 = 0x51f;
    obj->at0c4.u32 = 0xfae1;
    obj->at0cc.u32 = 0xfae1;
    ScaleAt(obj, HUDADDR(obj, at0bc));
    ScaleAt(obj, HUDADDR(obj, at0c4));
    ScaleAt(obj, HUDADDR(obj, at0cc));
    obj->at0c0.u32 = (*(u32a *)&g_panelRects2[14].top);
    obj->at0c8.u32 = (*(u32a *)&g_panelRects2[14].bottom);
    obj->at0d0.u32 = (*(u32a *)&g_panelRects2[15].bottom);
    g_hudLayout.quad[0].x = obj->pane->left + obj->at0bc.u32;
    g_hudLayout.quad[0].y = (int32_t)obj->at0c0.u32;
    g_hudLayout.quad[1].x = obj->pane->left + obj->at0c4.u32;
    g_hudLayout.quad[1].y = (int32_t)obj->at0c0.u32;
    g_hudLayout.quad[2].x = obj->pane->left + obj->at0c4.u32;
    g_hudLayout.quad[2].y = (int32_t)obj->at0c8.u32;
    g_hudLayout.quad[3].x = obj->pane->left + obj->at0bc.u32;
    g_hudLayout.quad[3].y = (int32_t)obj->at0c8.u32;
    for (i = 0; i < 0x100; i++) {
        uint32_t low = (i >= 0xe0 && i < 0x100) ? ((uint32_t)i & 0x1f) : ((uint32_t)i & 0xf);

        if ((int32_t)low <= 0xf)
            g_hudLayout.ramp[i] = (uint8_t)((uint32_t)i - low);
        else
            g_hudLayout.ramp[i] = (uint8_t)((uint32_t)i - 0xf);
    }
}

// FUNCTION: HGSIM 0x10050c5b
void __cdecl Hud_LayoutAll(void)
{
    static const int order[7] = {18, 2, 11, 22, 27, 28, 29};   /* g_hudPanels (data/hud9.h) */
    int i;

    Hud_LayoutCockpit(HUD_PANEL(24));
    Hud_LayoutGauges(HUD_PANEL(14));
    for (i = 0; i < 7; i++)
        Hud_LayoutCorner(HUD_PANEL(order[i]));
    for (i = 0; i < 7; i++)
        Hud_LayoutPanelA(HUD_PANEL(order[i]));
    for (i = 0; i < 7; i++)
        Hud_LayoutPanelB(HUD_PANEL(order[i]));
    for (i = 0; i < 7; i++)
        Hud_LayoutPanelC(HUD_PANEL(order[i]));
    Hud_LayoutBottom(HUD_PANEL(22));
    Hud_LayoutBottom(HUD_PANEL(2));
    Hud_LayoutBottom(HUD_PANEL(11));
    Hud_LayoutBottom(HUD_PANEL(18));
    Hud_LayoutBottom(HUD_PANEL(27));
    Hud_LayoutBottom(HUD_PANEL(28));
    Hud_LayoutBottom(HUD_PANEL(29));
}
