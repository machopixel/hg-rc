#include "../hud/camera_pop.h"
#include "../menu/rect_scale.h"
#include "../hud/pane_fit.h"
#include "../core/game_pause.h"
#include "../util/access.h"
#include "../hud/gfx_draw_2.h"
#include "../crt/crt_c.h"
#include "../data/effects.h"
#include "../data/display.h"
#include "../data/fxdata.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "display_size.h"
static const char g_displayNameVesa768[12] = "VESA768.DLL";  /* "VESA768.DLL" (was 0x1014b6e4) */
static const char g_displayNameVesa480[12] = "VESA480.DLL";  /* "VESA480.DLL" (was 0x1014b6d8) */
static const char g_displayNameMcga[12] = "MCGA.DLL";  /* "MCGA.DLL" (was 0x1014b6cc) */

// FUNCTION: HGSIM 0x10086d8d
void __cdecl Display_SizeFromDriverName(const char *name)
{
    if (Str_CompareNoCase(name, g_displayNameMcga) == 0) {          /* "MCGA.DLL" */
        g_window.mode.w = (int32_t)(u32a)(320);
        g_window.mode.h = (int32_t)(u32a)(200);
    } else if (Str_CompareNoCase(name, g_displayNameVesa480) == 0) {   /* "VESA480.DLL" */
        g_window.mode.w = (int32_t)(u32a)(640);
        g_window.mode.h = (int32_t)(u32a)(480);
    } else if (Str_CompareNoCase(name, g_displayNameVesa768) == 0) {   /* "VESA768.DLL" */
        g_window.mode.w = (int32_t)(u32a)(1024);
        g_window.mode.h = (int32_t)(u32a)(768);
    } else {
        g_window.mode.w = (int32_t)(u32a)(320);
        g_window.mode.h = (int32_t)(u32a)(200);
    }
}
