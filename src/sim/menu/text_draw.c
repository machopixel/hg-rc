#include "../hud/pane_angle.h"
#include "../gear/obj_tree.h"
#include "../hud/render_submit.h"
#include "../util/access.h"
#include "../view/view.h"
#include "../world/str_compare.h"
#include "../libm/hg_math.h"
#include "../crt/hg_winheap.h"
#include "../hud/gfx_draw_2.h"
#include "../hud/gfx_draw.h"
#include "../util/util.h"
#include "../data/pool.h"
#include "../data/fxdata.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../crt/str_compare.h"
#include "../gfx/gfx_draw_5.h"
#include "../gfx/gfx_shape.h"
#include "text_draw.h"
#include "text_glyph.h"
#include "../util/rect_scale_5.h"

// FUNCTION: HGSIM 0x1008dba2
void __cdecl Text_DrawWrapped(const ScreenRect *pane, const char *text, void *font)
{
    uint32_t len;
    char *copy, *end, *p, *start, *save;
    int32_t pos[2], w, h, lineh, x;

    if (pane == 0 || text == 0 || font == 0)
        return;
    len = Str_Length(text);
    if (len == 0)
        return;
    copy = (char *)Hg_HeapAlloc(g_heapCurrent, 1, len + 1);
    p = copy;
    end = copy + len;
    Str_Copy(copy, text);
    Rect_ScalePoint(pane, SCREEN_POINT_OF(g_fxPanePoint), SCREEN_POINT_OF(pos));
    w = (int32_t)((uint32_t)pane->right - (uint32_t)pane->left);
    h = (int32_t)((uint32_t)pane->bottom - (uint32_t)pane->top);
    lineh = Gfx_FontHeight((const uint8_t *)(font));
    while (p <= end && pos[1] < h) {
        start = p;
        x = pos[0];
        while (p <= end && *p != '\n') {
            if (g_textMultiByte != 0)
                x += Text_GlyphIndex(font, (int)(signed char)*p);
            else
                x += Gfx_GlyphWidth((const uint8_t *)(font), (int)(signed char)*p);
            if (x > w)
                break;
            p++;
        }
        if (p <= end) {
            if (*p == '\n') {
                *p = 0;
            } else {
                save = p;
                while (p >= start && *p != ' ' && *p != '\t')
                    p--;
                if (p < start)
                    p = save;
                *p = 0;
            }
        }
        if (*start != 0) {
            if (g_textMultiByte != 0)
                Gfx_DrawText16((void *)pane, pos[0], pos[1], (const uint8_t *)(font), (const uint8_t *)(start), (const uint8_t *)(((void *)g_hudFont.style)));
            else
                Gfx_DrawText((void *)pane, pos[0], pos[1], (const uint8_t *)(font), (const uint8_t *)(start), (const uint8_t *)(((void *)g_hudFont.style)));
        }
        pos[1] += lineh;
        p++;
    }
    Hg_HeapFree(g_heapCurrent, 1, copy);
}
