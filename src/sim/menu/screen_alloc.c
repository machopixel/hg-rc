#include "../gear/screen_alloc.h"
#include "../data/screenmode.h"
#include "../util/access.h"
#include "../data/gearblock.h"
#include "../crt/heap_alloc.h"
#include "../gear/heap_alloc.h"
#include "../view/view.h"
#include "../util/util.h"
#include "../render/light_set_2.h"
#include "../gear/camera_set.h"
#include "../ai/weapon_select_2.h"
#include "../gear/gearword_low.h"
#include "../world/str_compare.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/view9.h"
#include "../debug/cheat_reset.h"
#include "screen_alloc.h"
#include "screen_nearest.h"
#include "../view/camera_set_2.h"
#include "../view/view_set.h"


// FUNCTION: HGSIM 0x10034b30
int __cdecl Screen_AllocMode(void)
{
    ScreenMode *rec;

    g_screen.modeRecord = Heap_AllocZero(sizeof(ScreenMode));
    if (g_screen.modeRecord == 0)
        return 0;
    rec = g_screen.modeRecord;
    rec->width = ((u32a)g_window.mode.w);
    g_screen.modeRecord->height = ((u32a)g_window.mode.h);
    g_screen.modeRecord->at08 = 1;
    g_screen.modeRecord->colours = 0x100;
    g_screen.modeRecord->at10 = 1;
    g_screen.modeRecord->at14 = 0;
    g_screen.pixelCount = ((u32a)g_window.mode.w) * ((u32a)g_window.mode.h);
    g_screen.width = ((u32a)g_window.mode.w);
    g_screen.height = ((u32a)g_window.mode.h);
    g_screen.lastX = ((u32a)g_window.mode.w) - 1u;
    g_screen.lastY = ((u32a)g_window.mode.h) - 1u;
    g_screen.centreX = (*(s32a *)&g_screen.width) / 2;
    g_screen.centreY = (*(s32a *)&g_screen.height) / 2;
    return 1;
}

// FUNCTION: HGSIM 0x10034c11
int __cdecl Screen_SetupViewport(void)
{
    int result = 0;

    if (Screen_AllocMode() != 0) {
        Screen_NearestMode(g_screen.modeRecord);
        Camera_SetAspect(g_screen.modeRecord);
        g_screen.pane.image = &g_screen.rect;
        g_screen.pane.left = 0;
        g_screen.pane.top = 0;
        g_screen.pane.right = (int32_t)(g_screen.modeRecord->width - 1u);
        g_screen.pane.bottom = (int32_t)(g_screen.modeRecord->height - 1u);
        g_viewRect = g_screen.pane;
        result = 1;
        View_SetRects(&g_screen.pane);
        Cheat_ResetTranslate();
        g_animLoaded = 1;
    }
    return result;
}
