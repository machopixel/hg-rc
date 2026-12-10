#include "fx_draw.h"
#include "../data/viewlayout.h"
#include "../view/screen_types.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../gear/obj_tree.h"
#include "gfx_draw.h"
#include "../data/hud.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "viewcalls.h"
#include "../misc/viewcalls.h"
#include "../render/gfx_draw.h"
#include "../util/math_atan.h"
static const float g_render90C = 90.0f;  /* (was 0x1012b9d0) */

/* The compass needles. */

typedef void(__cdecl *W8xNeedleFn)(void *pane, float angle, int32_t *end);

/* The pane colour: through the word table 0x101659e0 (the high-colour mode, the only one). */
static void W8x_Line(ScreenRect *pane, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, uint32_t colour)
{
    W30_Line(pane, x0, y0, x1, y1, 0, g_hudColours[colour]);
}

/* The two needles of the compass: the angle turned to the pane, half the spread (lookup of 1.0 and camera +0x18). */
static void W8x_Needles(ScreenRect *pane, ViewLayout *view, float angle)
{
    const uint32_t *info = view->settings;
    int32_t c[2], end[2];
    float a, half;

    a = (float)(W8X9_CALL_100fcb30(W8X9_CALL_100fcb30((double)angle, 360.0) + g_render360C, 360.0));
    c[0] = (int32_t)((uint32_t)pane->right - (uint32_t)pane->left + 1) >> 1;
    c[1] = (int32_t)((uint32_t)pane->bottom - (uint32_t)pane->top + 1) >> 1;
    half = (float)((double)Math_AtanTable(1.0f, g_camera->fov.f32));
    a = (float)((double)g_render90C - (double)a);
    if (!View_HasRoutine(view->routines[3]))
        return;
    View_Needle(view->routines[3], (const void *)pane, (float)((double)a - (double)half), end);
    W8x_Line(pane, (uint32_t)c[0], (uint32_t)c[1], (uint32_t)end[0], (uint32_t)end[1], info[11]);
    View_Needle(view->routines[3], (const void *)pane, (float)((double)a + (double)half), end);
    W8x_Line(pane, (uint32_t)c[0], (uint32_t)c[1], (uint32_t)end[0], (uint32_t)end[1], info[11]);
}

// FUNCTION: HGSIM 0x1009ace7
void __cdecl Hud_DrawCompassNeedles(ViewLayout *view, float angle)
{
    W8x_Needles((void *)view->pane, view, angle);
}

// FUNCTION: HGSIM 0x1009ae96
void __cdecl Hud_DrawNeedles(ScreenRect *pane, ViewLayout *view, float angle)
{
    W8x_Needles(pane, view, angle);
}

