#include "../fx/fx_step.h"
#include "../data/units.h"
#include "../files/settings_get.h"
#include "../fx/fx_new.h"
#include "../files/settings_set.h"
#include "../util/access.h"
#include "../gear/sound_pan.h"
#include "../weapon/obj_box.h"
#include "../world/camera_load.h"
#include "fx_draw.h"
#include "../files/cache_load.h"
#include "../view/detail.h"
#include "../data/effects.h"
#include "../data/views.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "../gear/anim_frame_2.h"
#include "hud_colour.h"
#include "../data/animpair.h"
#include "../crt/str_compare.h"
#include "../view/view_draw.h"

/* The original copies a rect record with `rep movsd`: 5 dwords, upwards (sizeof(ScreenRect) on 32-bit). */
static void Copy5(ScreenRect *dst, const ScreenRect *src)
{
    Mem_Move(dst, src, sizeof(ScreenRect));
}

// FUNCTION: HGSIM 0x1009b8d8
int32_t __cdecl Hud_ColourBlock(int32_t flip, ViewLayout *view, const AnimPair *pair, int32_t apply)
{
    ScreenRect *cur = &view->pane->rect;   /* the view's pane */
    int32_t found = 1;
    const ScreenRect *block = Anim_FrameRect(flip, pair);

    if (block == 0) {
        found = 0;
        if (apply != 0)
            block = flip == 0 ? pair->setup->rectB : pair->setup->rectA;
    }
    if (block != 0) {
        Copy5(view->savedPane, cur);
        Copy5(cur, block);
        View_DrawCamera();
        Copy5(cur, view->savedPane);
        if (apply != 0) {
            Copy5(&g_screen.pane, block);
            g_screen.refresh = 1;
        }
    }
    return found;
}
