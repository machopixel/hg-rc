#include "../debug/mono_clear.h"   /* g_monoScreen */
#include "../world/mono_clear.h"
#include "../world/world_reset.h"
#include "../world/gear_copy.h"
#include "../ai/segment_compute.h"
#include "../world/node_set.h"
#include "../util/util.h"
#include "../util/x87_less.h"
#include "../view/view.h"
#include "../world/camera_load.h"
#include "../world/cell_insert.h"
#include "../util/access.h"
#include "../debug/camera_update.h"
#include "../debug/frame_render.h"
#include "render_draw_2.h"
#include "../view/mat3x4_invert.h"
#include "../hud/render_submit.h"
#include "../misc/plugin_load.h"
#include "../world/keyboard_flush.h"
#include "../hud/gfx_draw_2.h"
#include "../view/detail.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "routes.h"
#include "../data/consts9.h"
#include "../data/view9.h"
#include "render_init.h"

// FUNCTION: HGSIM 0x10034cca
void __cdecl Render_Init(void)
{
    /* The original first made its graphics library's code (0x100f4fd4..0x100f9e9a, from 0x100f9eb7) writable with
       VirtualProtect, for the library's self-modifying code (error 0x4d when that failed). The C library
       modifies no code, so that step is left out. */
    View_AllocPolyBuffers(0x400, 0xbb8);
    g_polyLimit = 0xb54;
    World_ResetCells();
    g_renderOptions.frameDriver = FRAME_DRIVER_SCENE;
    g_renderOptions.objectFilter = OBJECT_FILTER_VIEW;
    g_renderOptions.vertexProject = VERTEX_PROJECT_SCENE;     /* ProjectVertex (was 0x1000318e) */
    g_renderOptions.polyEmit = POLY_EMIT_SCENE;
    g_renderOptions.polyDriver = POLY_DRIVER_SCENE;
    g_colourWord84 = 0xff;
    if (g_renderOptions.skyOn != 0 || g_renderOptions.groundOn != 0)
        g_renderOptions.skyClear = 0;
    g_renderOptions.flags = g_renderOptions.flags | 8;
}
