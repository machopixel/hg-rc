#include "hud_draw_13.h"
#include "fx_draw.h"
#include "render_submit.h"
#include "ai_choose.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "cache_load.h"
#include "gfx_draw.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/viewlayout.h"
#include "../crt/str_compare.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../render/gfx_draw.h"

// FUNCTION: HGSIM 0x1009a137
void __cdecl Hud_DrawNavLabel(ViewLayout *obj)
{
    ScreenRect *pane = &obj->pane->rect;
    char label[12];

    /* the original loads the current unit's record pointer and never uses it */
    (void)*(UnitPtr volatile *)&g_units[((s32a)g_playerSelf)];
    Hud_MarkNavPoints(obj);
    if (((u32a)g_gameMode) != 4) {
        float fx = (float)((int32_t)((uint32_t)pane->right - (uint32_t)pane->left + 1) >> 1);
        float fy = (float)((int32_t)((uint32_t)pane->bottom - (uint32_t)pane->top + 1) >> 1);
        const char *text = obj->labels[0];
        uint32_t len = Str_Length(text);
        void *shape;

        Str_CopyN(label, text, 8);
        if ((int32_t)len >= 8)
            len = 7;
        label[len + 1] = 0;
        shape = Cache_Load((char *)(label), (char *)((void *)FILE_EXT(FX_SHP)), (uint32_t *)(0));
        if (shape != 0) {
            uint32_t x = (uint32_t)Render_Ftol((double)fx);
            uint32_t y = (uint32_t)Render_Ftol((double)fy);

            W30_Shape(pane, (const uint8_t *)(shape), 0, x, y);
            Name_Release((const uint32_t *)label, (const char *)FILE_EXT(FX_SHP));
            Hud_MarkUnits(obj);
        }
    }
    Hud_MarkTarget(obj);
}
