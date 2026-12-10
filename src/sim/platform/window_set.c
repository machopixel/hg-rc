#include "../ai/entry_collect.h"
#include "../../platform/plat.h"
#include "../debug/mono_clear.h"
#include "../net/sky_set.h"
#include "../misc/menu_key.h"
#include "../world/str_compare.h"
#include "../crt/crt_c.h"
#include "../hud/screen_state.h"
#include "../data/renderstate.h"
#include "drivers.h"
#include "../data/display.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../menu/screen_state.h"
#include "window_set.h"

// FUNCTION: HGSIM 0x100381d0
void __cdecl Window_SetMode(const uint32_t *rec)
{
    void *window = Plat_GameWindow();
    int sw, sh;

    if (rec == 0)
        return;
    /* The original sets the window's style (SetWindowLongA: rec[2] with WS_VISIBLE, a type-2 class keeping its
       frame) and places a type-2 window (SetWindowPos to [0x109e3780..]). Now one SDL3 placement: a type-2 class gets a
       framed window with that client rectangle, unless it
       covers the whole screen; the others (the renderer) borderless full screen, where the original's popup kept
       the window's desktop size. */
    Plat_ScreenSize(&sw, &sh);
    if (rec[1] == 2) {
        /* 1.2 screen kinds 0..4 (DirectDraw, DISPDIB): unreachable, kept as commented code by decision */
//         if (g_displayDriver != 0 && g_displayDriver->kind == DISPLAY_KIND_DDRAW) {
//             g_readoutTime = Plat_TimeMs();
//             g_eventLockUntil = g_readoutTime + 0xbb8;
//             g_window.posLocked = 1;
//         }
        Plat_WindowPlace(window, ((int32_t)g_window.kept[2]) >= sw && ((int32_t)g_window.kept[3]) >= sh, ((int32_t)g_window.kept[0]),
                         ((int32_t)g_window.kept[1]), ((int32_t)g_window.kept[2]), ((int32_t)g_window.kept[3]));
        if (g_simRunning != 0 && Screen_State(5) == 0)
            Plat_CursorVisible(1);
    } else {
        Plat_WindowPlace(window, 1, 0, 0, sw, sh);
        if (g_simRunning != 0)
            Plat_CursorVisible(0);
    }
    if (sw <= (int32_t)g_renderDriver.width && sh <= (int32_t)g_renderDriver.height)
        g_renderMode = 1;
    else
        g_renderMode = rec[1];
}
