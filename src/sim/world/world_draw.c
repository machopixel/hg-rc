#include "../debug/debug_print.h"
#include "../data/modelobject.h"
#include "../util/access.h"
#include "../view/view.h"
#include "../gear/model_point.h"
#include "../crt/crt_f.h"
#include "../misc/plugin_load.h"
#include "../render/render_draw_2.h"
#include "../render/archive_item.h"
#include "../hud/gfx_draw_2.h"
#include "../data/math.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/strings9.h"
#include "../debug/debug_trig_tables.inc"
#include "../data/renderstate.h"
#include "../data/records9.h"
#include "../render/scene_after.h"
#include "world_draw.h"

// FUNCTION: HGSIM 0x1008fce3
void __cdecl World_DrawCells(uint32_t flags)
{
    int i;
    CellHead *node;

    if (flags & 1)
        Render_DrawBackground((void *)g_camera);
    World_AllCells();
    for (i = 0; (node = g_visibleCells[i]) != 0; i++)
        Scene_DeferList(CELL_MODEL(node));
    Scene_AfterDeferNone();
}
