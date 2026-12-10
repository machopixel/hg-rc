#include "hud_draw_7.h"
#include "../data/animpair.h"
#include "../data/hudobject.h"
#include "../view/view.h"
#include "../world/cell_insert.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../ai/ai_state_2.h"
#include "gfx_draw_2.h"
#include "../data/views.h"
#include "../data/pool.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../gear/anim_frame.h"
#include "hud_draw.h"
#include "../util/list_insert.h"

/* Runs 0x100c7deb(obj) with the record copied into g_viewRects[7] and into [obj+0xec]. */
static void W7q_RunWithRecord(HudPtr obj, const ScreenRect *record)
{
    ScreenRect *global = &g_viewRects[7];
    ScreenRect savedGlobal = *global;
    ScreenRect savedObj = *obj->pane;

    *global = *record;
    *obj->pane = *record;
    Hud_DrawTargetView(obj);
    *global = savedGlobal;
    *obj->pane = savedObj;
}

// FUNCTION: HGSIM 0x100c81ed
void __cdecl Hud_DrawRange(HudPtr obj)
{
    HudPtr o= obj;
    AnimPair *pair;
    ScreenRect *record;

    if (o->shown.s16 == 0 || g_rangeInMetres == 0)
        return;
    pair = o->pair;
    if (pair != 0) {
        if (o->viewMode != 1)
            Pair_Start(pair);
        record = Anim_FrameRectAlt(0, pair);
        if (record != 0)
            W7q_RunWithRecord(o, record);
        else
            Hud_DrawTargetView(o);
    }
    o->viewMode = g_hudView.mode;
}

// FUNCTION: HGSIM 0x100c82e8
void __cdecl Hud_DrawRangeAlt(HudPtr obj)
{
    HudPtr o= obj;
    AnimPair *pair;
    ScreenRect *record;

    if (o->shown.s16 == 0 || g_rangeInMetres == 0)
        return;
    pair = o->pair;
    if (pair != 0) {
        if (o->viewMode != 0 && o->viewMode != 3 && o->viewMode != 4)
            Pair_Start(pair);
        record = Anim_FrameRectAlt(1, pair);
        if (record != 0)
            W7q_RunWithRecord(o, record);
    }
    o->viewMode = g_hudView.mode;
}
