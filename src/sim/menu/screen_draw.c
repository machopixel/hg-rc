#include <string.h>
#include "../../platform/plat.h"
#include "../misc/menu_key.h"
#include "../render/palette_fade.h"
#include "../fx/palette_release.h"
#include "../world/str_compare.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../sound/mono_show.h"
#include "../hud/camera_pop.h"
#include "../crt/crt_c.h"
#include "../data/platform.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "../debug/mono_show_2.h"
#include "screen_draw.h"
#include "../render/palette_release.h"

// FUNCTION: HGSIM 0x10035478
void __cdecl Screen_DrawOverlays(void)
{
    Mono_Dispatch();
    Palette_FadeStep();
    Palette_RestorePending();
    if (g_screen.refresh != 0) {
        Screen_Refresh((uint32_t)g_screen.pane.left + 1, (uint32_t)g_screen.pane.top + 1,
                       (uint32_t)g_screen.pane.right, (uint32_t)g_screen.pane.bottom);
        g_screen.pane = g_viewRect;
        g_hudMap = g_hudMapSaved;
        g_screen.refresh = 0;
    } else if (g_window.active != 0) {
        Screen_Present();
    }
}
