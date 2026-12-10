#include "../hud/cache_load.h"
#include "../view/screen_types.h"
#include "../files/cache_compare.h"
#include "../ai/array_clear.h"
#include "../files/array_binary.h"
#include "../files/array_insert.h"
#include "../files/ai_partner.h"
#include "../ai/ai_pending.h"
#include "../hud/ai_choose.h"
#include "../files/ptrarray_create.h"
#include "../util/access.h"
#include "../files/node_set.h"
#include "../world/str_compare.h"
#include "../misc/math_abs.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../crt/crt_f.h"
#include "../crt/crt_str_2.h"
#include "../crt/crt_get_2.h"
#include "../crt/hg_winheap.h"
#include "../world/keyboard_flush.h"
#include "../ai/win_aux.h"
#include "../mem/mem.h"
#include "../crt/hg_rest.h"
#include "../files/crt_f.h"
#include "../crt/crt_f_2.h"
#include "../world/cache_release.h"
#include "../files/hud_draw.h"
#include "../hud/gfx_draw_2.h"
#include "../data/lang.h"
#include "../data/platform.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "../data/texts.h"
#include "../routines.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/strings10.h"
#include "../gfx/gfx_draw.h"
#include "display_shutdown.h"

// FUNCTION: HGSIM 0x100b8938
void __cdecl Display_Shutdown(void)
{
    int answer;

    /* the original first kills the loading animation's multimedia timer when [0x1017d5cc] holds one
       (timeKillEvent, then timeEndPeriod([0x10199448])); only the original Windows loading animation started it, and
       ours never does: deleted */
    if (g_animBackground != 0) {
        Hg_HeapFree(g_heapCurrent, 1, BYTES(g_animBackground));
        g_animBackground = 0;
    }
    if (g_animFrames != 0) {
        Hg_HeapFree(g_heapCurrent, 1, BYTES(g_animFrames));
        g_animFrames = 0;
        g_animFrameCount = 0;
    }
    if (g_window.active != 0)
        answer = Display_Ask();
    else
        answer = -1;
    if (answer == 0) {
        g_animDraw.image.pixels = g_screen.rect.pixels;
        g_animDraw.image.maxX = g_screen.rect.maxX;
        Gfx_FillPane(&g_animDraw.pane, 0xf0);
        Screen_CopyRect(g_animBoxX, g_animBoxY,
                                                                 g_animBoxX + 0x27f, g_animBoxY + 0x1df);
    }
}
