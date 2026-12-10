#include "../world/grid_free.h"
#include "../../platform/plat.h"
#include <stdint.h>
#include "../core/core.h"
#include "../world/hg_heap.h"
#include "../../platform/damagelog.h"
#include "misc_defs_4.h"
#include "../data/renderstate.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../menu/screen_refresh_2.h"
#include "misc_refresh.h"
static const char g_strToggleFullScreen4PauseTimerFALSE[40] = "ToggleFullScreen(4): pause_timer(FALSE)";  /* ToggleFullScreen(4): pause_timer(FALSE) (was 0x1013a498) */
static const char g_strToggleFullScreen3PauseTimerFALSE[40] = "ToggleFullScreen(3): pause_timer(FALSE)";  /* ToggleFullScreen(3): pause_timer(FALSE) (was 0x1013a470) */
static const char g_strToggleFullScreen1PauseTimerTRUE[40] = "ToggleFullScreen(1): pause_timer(TRUE)";  /* ToggleFullScreen(1): pause_timer(TRUE) (was 0x1013a370) */

typedef void(__cdecl *W4uLog1Fn)(const void *format);
typedef void(__cdecl *W4uLog7Fn)(const void *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e,
                                 uint32_t f);

#define ACTIVE g_fullScreenBusy

// FUNCTION: HGSIM 0x10037f71
void __cdecl ToggleFullScreen(void)
{
    ScreenDriver *target = 0;

    if (ACTIVE != 0)
        return;
    if (g_windowCoversDisplay == 0 && !(g_displayWidth > (int32_t)g_renderDriver.width || g_displayHeight > (int32_t)g_renderDriver.height))
        return;
    Debug_DamageLogPrint((const char *)(((uint8_t *)g_strToggleFullScreen1PauseTimerTRUE)));
    Timer_Pause(0x80, 1);
    if (g_displayDriver->kind == DISPLAY_KIND_PLUGIN) {
        /* Deviation: with the renderer (display class 3,
           Vulkan) Alt+Enter switches the window between borderless full screen and a framed window, keeping the
           renderer. The original looked for a windowed display driver (the GDI one, mode 5) and moved the whole
           display to it, which cannot show the 3D. */
        void *window = Plat_GameWindow();
        int sw, sh, w, h;

        if (Plat_WindowIsFullscreen(window)) {
            Plat_ScreenSize(&sw, &sh);
            Plat_WindowedSize(&w, &h);
            Plat_WindowPlace(window, 0, (sw - w) / 2, (sh - h) / 2, w, h);
        } else {
            Plat_WindowPlace(window, 1, 0, 0, 0, 0);
        }
        if (g_simRunning == 0) {
            Debug_DamageLogPrint((const char *)(((uint8_t *)g_strToggleFullScreen4PauseTimerFALSE)));
            Timer_Pause(0x80, 0);
        }
        return;
    }
    /* 1.2 screen kinds 0..4 (DirectDraw, DISPDIB): unreachable, kept as commented code by decision */
//     if (g_displayDriver->mode == 1) {
//         for (i = 0; i < 7; i++) {
//             DisplayDriver *other;
//
//             target = Screen_OfKind((uint32_t)i);
//             other = Display_OfIndex(target->display);
//             if (target->available != 0 && other->mode == 2)
//                 break;
//         }
//         if (i == 7) {
//             Screen_RefreshNone();
//             if (g_simRunning == 0) {
//                 Debug_DamageLogPrint((const char *)(((uint8_t *)g_strToggleFullScreen2PauseTimerFALSE)));
//                 Timer_Pause(0x80, 0);
//             }
//             return;
//         }
//     } else
    /* the windowed (GDI) display, the only one that gets here: back to the saved screen driver */
    {
        if (g_screenDriverSaved == 0) {
            Screen_RefreshNone();
            if (g_simRunning == 0) {
                Debug_DamageLogPrint((const char *)(((uint8_t *)g_strToggleFullScreen3PauseTimerFALSE)));
                Timer_Pause(0x80, 0);
            }
            return;
        }
        target = g_screenDriverSaved;
        /* the original's GetWindowRect: the client rectangle, as the window is placed by it (Plat_WindowPlace) */
        Plat_WindowRect(Plat_GameWindow(), ((int32_t *)g_window.kept));
        g_window.kept[2] = g_window.kept[2] - g_window.kept[0];
        g_window.kept[3] = g_window.kept[3] - g_window.kept[1];
    }
    Screen_Close();
    g_screenDriver = target;
    Screen_Open((struct GfxScreenImage *)g_paletteSource, (int)g_renderDriver.width, (int)g_renderDriver.height);
    Display_SetPalette(0, 0x100, (g_displayPalette), 1);
    g_window.mouse.captured = 1;
    if (g_simRunning == 0) {
        Debug_DamageLogPrint((const char *)(((uint8_t *)g_strToggleFullScreen4PauseTimerFALSE)));
        Timer_Pause(0x80, 0);
    }
}
