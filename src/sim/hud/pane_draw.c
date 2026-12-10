#include "pane_draw.h"
#include "../view/screen_types.h"
#include "../core/game_pause.h"
#include "camera_pop.h"
#include "../core/game_resume.h"
#include "pane_fit.h"
#include "../ai/fns.h"
#include "../gear/sound_play.h"
#include "../misc/debug_unit.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../view/view.h"
#include "input_poll.h"
#include "../world/keyboard_flush.h"
#include "screen_state.h"
#include "../gear/obj_tree.h"
#include "pane_angle.h"
#include "cache_load.h"
#include "gfx_draw_2.h"
#include "gfx_draw.h"
#include "../world/cache_dump.h"
#include "../data/keys.h"
#include "../data/input.h"
#include "../data/netgame.h"
#include "../data/pool.h"
#include "../data/labels.h"
#include "../data/hud.h"
#include "../data/fxdata.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../gfx/gfx_draw.h"
#include "../gfx/gfx_draw_2.h"
#include "../gfx/gfx_shape.h"
#include "../input/keyboard_flush.h"
#include "../render/gfx_draw.h"
#include "../util/math_atan.h"
#include "../util/math_slope.h"
#include "../util/rect_scale_5.h"


typedef void(__cdecl *W8xDriverFn)(void);
/* The display driver's routine +0x18 (the driver table [0x1015e68c]). */

static int W8x_Shape(ScreenRect *pane, void *shape, uint32_t number, uint32_t x, uint32_t y)
{
    return W30_Shape(pane, (const uint8_t *)(shape), number, x, y);
}

// FUNCTION: HGSIM 0x1008e0fe
void __cdecl Pane_TileShape(ScreenRect *pane, void *shape, uint32_t number)
{
    uint32_t size, x = 0, y = 0;
    int32_t w, h, nx, ny, i, j;

    if (pane == 0 || shape == 0)
        return;
    size = Gfx_ShapeHeader((const uint8_t *)(shape), number);
    w = (int32_t)size >> 16;
    h = (int32_t)(size & 0xffff);
    nx = (int32_t)((uint32_t)pane->right - (uint32_t)pane->left + (uint32_t)w) / w;
    ny = (int32_t)((uint32_t)pane->bottom - (uint32_t)pane->top + (uint32_t)h) / h;
    for (j = 0; j < ny; j++) {
        for (i = 0; i < nx; i++) {
            W8x_Shape(pane, shape, number, x, y);
            x += (uint32_t)w;
        }
        x = 0;
        y += (uint32_t)h;
    }
}

/* Half the pane's width and height ((right - left + 1) >> 1, (bottom - top + 1) >> 1). */
static void W8x_Centre(const ScreenRect *rect, int32_t *c)
{
    c[0] = (int32_t)((uint32_t)rect->right - (uint32_t)rect->left + 1) >> 1;
    c[1] = (int32_t)((uint32_t)rect->bottom - (uint32_t)rect->top + 1) >> 1;
}

// FUNCTION: HGSIM 0x1008e320
int32_t *__cdecl Pane_AnglePoint(const ScreenRect *rect, float angle, int32_t *out)
{
    int32_t c[2];
    uint32_t flags = 0;
    float a, s, k, slope = 0.0f;

    a = (float)(W8X8_CALL_100fcb30(W8X8_CALL_100fcb30((double)angle, 360.0) + g_render360B, 360.0));
    W8x_Centre(rect, c);
    flags = (flags & ~1u) | ((a >= g_render90 && !(a > g_render270)) ? 1u : 0u);
    flags = (flags & ~2u) | ((!(a > g_render180) ? 1u : 0u) << 1);
    s = (float)((double)Math_SinTable((float)((double)a + (double)g_render90)));
    k = (float)((double)Math_SinTable(a));
    k = (float)((double)k * (double)g_camera->aspect.f32);
    /* the slope is left unset when Math_SlopeOrOne reports a small sine; the modes with bit 2 set do not read it */
    flags = (flags & ~4u) | (((uint32_t)Math_SlopeOrOne(s, k, &slope) & 1) << 2);
    slope = (float)(-(double)slope);
    Pane_FitRatio(c, flags, slope, out);
    return out;
}

// FUNCTION: HGSIM 0x1008e9af
int32_t *__cdecl Pane_DirectionTo(const ScreenRect *rect, const int32_t *pt, int32_t *out)
{
    int32_t c[2], dx, dy, q;
    uint32_t flags = 0, big;
    float slope;

    W8x_Centre(rect, c);
    dx = (int32_t)((uint32_t)c[0] - (uint32_t)pt[0]);
    if (dx >= 0)
        flags |= 1;
    dy = (int32_t)((uint32_t)c[1] - (uint32_t)pt[1]);
    if (dy >= 0)
        flags |= 2;
    big = 1;
    if (dx != 0) {
        q = dy / dx;
        if (q <= 0x7fff && q >= -0x8000)
            big = 0;
    }
    flags = (flags & ~4u) | (big << 2);
    dy = Render_Ftol((double)dy / (double)g_camera->aspect.f32);
    slope = (float)((double)Math_AtanTable((float)dy, (float)dx));
    Pane_EdgePoint(rect, (const int32_t *)(c), flags, Float_OfBits(Bits_OfFloat(slope)), out);
    return out;
}
