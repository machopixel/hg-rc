#include "../view/screen_types.h"
#include "../data/animpair.h"
#include "hudobj_set_2.h"
#include "../data/targetrecord.h"
#include "../data/hudobject.h"
#include "../view/view.h"
#include "../files/rect_to.h"
#include "../data/screen9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../util/rect_scale_5.h"
#include "../util/rect_to.h"


// FUNCTION: HGSIM 0x100289a2
void __cdecl HudObj_SetRect(HudPtr dst, const struct ScreenRect *src)
{
    dst->pane = (ScreenRect *)src;
    dst->left.u16 = (uint16_t)src->left;
    dst->top.u16 = (uint16_t)src->top;
    dst->width.u16 = (uint16_t)((uint32_t)src->right - (uint32_t)src->left + 1);
    dst->height.u16 = (uint16_t)((uint32_t)src->bottom - (uint32_t)src->top + 1);
}

// FUNCTION: HGSIM 0x10028a84
void __cdecl HudObj_Show(HudPtr obj)
{
    obj->shown.u16 = 1;
}

// FUNCTION: HGSIM 0x1002b92d
void __cdecl Cockpit_ScaleRects(void)
{
    int i;

    for (i = 0; i < 0x1E; i++) {
        ScreenRect *rect = &g_panelRects2[i];
        ScreenPoint *point = &g_cockpit.scaled[i];
        AnimPair *q;

        Rect_ToFraction(rect, rect);
        View_ScaleRect(((void *)&g_screen.rect), rect, rect);
        Rect_ScalePoint(rect, point, point);
        q = g_cockpit.call124[i];
        if (q != 0) {
            const AnimPairSetup *s = q->setup;
            ScreenRect *r;

            r = s->rectA;
            r->image = &g_screen.rect;
            Rect_ScaleToRect(rect, r, r);
            r = s->rectB;
            r->image = &g_screen.rect;
            Rect_ScaleToRect(rect, r, r);
            r = s->out;
            r->image = &g_screen.rect;
        }
    }
}
