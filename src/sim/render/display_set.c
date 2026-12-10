#include "../misc/plugin_load.h"
#include "../../platform/plat.h"
#include "../ai/entry_collect.h"
#include "../menu/rect_scale.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/display.h"
#include "../data/renderstate.h"
#include "../platform/drivers.h"
#include "../data/game9.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "../crt/str_compare.h"
#include "../platform/window_after.h"
#include "../platform/window_set.h"
#include "display_set.h"


// FUNCTION: HGSIM 0x1003795b
int __cdecl Display_SetMode(int mode, uint32_t a, struct GfxImage *b, int width, int height, int menu)
{
    ScreenDriver *drv;
    DisplayDriver *table;
    int sw, sh;

    Mem_Fill(&g_screenFormat, 0, sizeof(g_screenFormat));
    /* 1.2 screen kinds 0..4 (DirectDraw, DISPDIB): unreachable, kept as commented code by decision */
//     if (mode == -1)
//         drv = Screen_OfKind(1);
//     else
    if (mode >= 0 && mode < 7)
        drv = Screen_OfKind((uint32_t)mode);
    else
        return 0;
    table = Display_OfIndex(drv->display);
    g_fullScreenBusy = a;
    Plat_ScreenSize(&sw, &sh);      /* the original's GetSystemMetrics(SM_CXSCREEN / SM_CYSCREEN), SDL3 */
    if (width <= 0 || height <= 0) {
        width = sw;
        height = sh;
    }
    g_window.kept[0] = 0;
    g_window.kept[1] = 0;
    g_window.kept[2] = (uint32_t)width;
    g_window.kept[3] = (uint32_t)height;
    if (sw <= width && sh <= height) {
        g_displayGdi.style = 0x80000000u;
        g_renderMode = 1;
    } else {
        g_displayGdi.style = 0xca0000;
        /* the original's AdjustWindowRect grew the rectangle by the window frame (style 0xca0000, menu); the
           window is now placed by its client area (Plat_WindowPlace in Window_SetMode), so the rectangle stays the
           client's, centred on the screen */
        (void)menu;
        g_window.kept[1] = (uint32_t)((int32_t)((uint32_t)sh - g_window.kept[3]) / 2);
        g_window.kept[0] = (uint32_t)((int32_t)((uint32_t)sw - g_window.kept[2]) / 2);
        g_renderMode = table->mode;
    }
    /* type 1: the original reads the screen size again into locals it never reads (dropped) */
    if (g_displayShowPending != 0) {
        g_renderDriver.width = (uint32_t)width;
        g_renderDriver.height = (uint32_t)height;
        Window_SetMode((const uint32_t *)table);
        g_displayDriver = table;
    } else if (g_screenDriver != drv || (uint32_t)width != g_renderDriver.width || (uint32_t)height != g_renderDriver.height) {
        Window_SetMode((const uint32_t *)table);
        Screen_Close();
    }
    g_screenDriver = drv;
    g_renderDriver.width = (uint32_t)width;
    g_renderDriver.height = (uint32_t)height;
    g_screenPixels = (uint32_t)width * (uint32_t)height;
    g_paletteSource = b;
    while (g_screenDriver->available != 0) {
        if (Screen_Open((struct GfxScreenImage *)b, width, height) == 0)
            break;
        Window_AfterMessageNone();     /* the original passes ("RefreshMode %d not available\n", driver +0): an empty print */
        g_screenDriver->available = 0;
        if (g_fullScreenBusy == 0 || g_screenDriver->kind == SCREEN_KIND_PLUGIN)
            return 0;
        g_screenDriver = Screen_OfKind(g_screenDriver->kind + 1);
    }
    if (g_displayShowPending != 0 && table->kind != DISPLAY_KIND_GDI) {
        /* ShowWindow(SW_SHOWDEFAULT) and UpdateWindow: SDL3 */
        Plat_WindowShow(Plat_GameWindow(), PLAT_SHOW_DEFAULT);
    }
    g_displayShowPending = 0;
    return 1;
}
