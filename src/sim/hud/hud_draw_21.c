#include <string.h>
#include "../data/hudobject.h"
#include "../data/animpair.h"
#include "../mission/objective_evaluate.h"
#include "../util/access.h"
#include "../view/view.h"
#include "../world/cell_insert.h"
#include "hud_draw_3.h"
#include "../data/views.h"
#include "../data/hud9.h"
#include "../gear/anim_frame.h"
#include "hud_draw_21.h"
#include "../util/list_insert.h"

// FUNCTION: HGSIM 0x10078a7f
void __cdecl Hud_DrawPanelFrame(HudPtr obj)
{
    ScreenRect savedEntry, savedRect;
    AnimPair *pair;
    ScreenRect *rect;
    ScreenRect *entry;

    if (obj->shown.s16 == 0 || obj->mode.u32 == 0 || obj->mode.u32 == 2 || obj->mode.u32 == 1)
        return;
    pair = obj->pair;
    if (pair != 0) {
        if (obj->viewMode != 0 && obj->viewMode != 3 && obj->viewMode != 4)
            Pair_Start(pair);
        rect = Anim_FrameRectAlt(1, pair);
        if (rect != 0) {
            entry = &g_viewRects[obj->view.u32];
            savedEntry = *entry;
            savedRect = *obj->pane;
            *entry = *rect;
            *obj->pane = *rect;
            Hud_DrawViewPane(obj);
            *entry = savedEntry;
            *obj->pane = savedRect;
        }
    }
    obj->viewMode = g_hudView.mode;
}
