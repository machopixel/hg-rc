#include "../world/node_turn.h"
#include "../data/drawsort.h"
#include "render_modes.h"
#include "../files/archive_alloc.h"
#include "../world/node_clear.h"
#include "../util/access.h"
#include "plugindisp_refresh.h"
#include <stdint.h>
#include "render_screen.h"
#include "../view/view.h"
#include "../debug/mono_layout.h"
#include "../world/cell_insert.h"
#include "../net/hud_save.h"
#include "../files/rect_to.h"
#include "../misc/fns_100d.h"
#include "../hud/weapon_muzzle.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../crt/crt_str_2.h"
#include "../crt/crt_ch.h"
#include "../mission/mercs_load.h"
#include "render_draw_2.h"
#include "../view/detail.h"
#include "../data/views.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "plugin.h"
#include "../data/strings9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "../hud/hud_save.h"
#include "scene_flush.h"

#define DEFERRED(i) (g_sortListStart[(i)].record)

/* the renderer's state call [0x109e3d40], 1.0's numbering */
#define W7O_STATE SetState

// FUNCTION: HGSIM 0x100a4c45
void __cdecl Scene_FlushDeferred(void)
{
    uint8_t saved[0x68];
    int32_t i;

    if (g_polyDraw.sortedFirst != 0)
        for (i = 0; i < ((int32_t)g_polyDraw.sortedFirst); i++)
            Render_SubmitPolygon(DEFERRED(i));
    if (g_polyDraw.sortedCount != 0)
        for (i = ((int32_t)g_polyDraw.sortedFirst); i < (int32_t)(g_polyDraw.sortedFirst + g_polyDraw.sortedCount - g_polyDraw.sortedSecond); i++)
            Render_SubmitPolygon(DEFERRED(i));
    if (g_polyDraw.sortedSecond != 0) {
        /* 1.2 (0x10091065): in its 3DFX / PowerVR mode, around the last group, state 0xe (1.0's 0xf) off and on */
        if (g_renderOptions.drawMode != 1)
            W7O_STATE(RENDER_STATE_LAST_GROUP, 0);
        Hud_SavePaneA(saved);
        g_renderOptions.effectsHold = 0;
        g_renderOptions.drawMode = 4;
        g_renderOptions.viewMode = 0;
        for (i = (int32_t)(g_polyDraw.sortedFirst + g_polyDraw.sortedCount - g_polyDraw.sortedSecond);
             i < (int32_t)(g_polyDraw.sortedFirst + g_polyDraw.sortedCount); i++)
            Render_SubmitPolygon(DEFERRED(i));
        Mem_Move((uint8_t *)&g_renderOptions, saved, sizeof(g_renderOptions));
        if (g_renderOptions.drawMode != 1)
            W7O_STATE(RENDER_STATE_LAST_GROUP, 1);
    }
    g_polyDraw.sortedSecond = 0;
    g_polyDraw.sortedCount = 0;
    g_polyDraw.sortedFirst = 0;
}
