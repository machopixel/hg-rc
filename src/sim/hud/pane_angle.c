#include "pane_angle.h"
#include "../view/screen_types.h"
#include "../gear/obj_tree.h"
#include "render_submit.h"
#include "../util/access.h"
#include "../view/view.h"
#include "../world/str_compare.h"
#include "../libm/hg_math.h"
#include "../crt/hg_winheap.h"
#include "gfx_draw_2.h"
#include "gfx_draw.h"
#include "../util/util.h"
#include "../data/pool.h"
#include "../data/fxdata.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../util/math_atan.h"
static const float g_renderTinyB = 1.00000001e-07f;  /* (was 0x1012b914) */

// FUNCTION: HGSIM 0x1008ec46
int32_t *__cdecl Pane_EdgePoint(const ScreenRect *rect, const int32_t *pt, uint32_t mode, float angle, int32_t *out)
{
    int32_t x = pt[0], y = pt[1];
    int32_t h = (int32_t)((uint32_t)rect->right - (uint32_t)rect->left + 1u) / 2 - 1;     /* wraps like the original */
    /* x87 at 53-bit precision: the int times the float rounds to double, as here */
    int32_t v = Render_Ftol((double)h * (double)g_camera->aspect.f32);
    int32_t rx, ry;

    h--;
    v--;
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3: {
        float fh = (float)h, fv = (float)v;
        /* float times float is exact in double */
        rx = x - Render_Ftol((double)Math_SinTable(angle + g_render90) * (double)fh);
        ry = y - Render_Ftol((double)Math_SinTable(angle) * (double)fv);
        break;
    }
    case 5:
        rx = x;
        ry = y + v;
        break;
    case 7:
        rx = x;
        ry = y - v;
        break;
    default:
        rx = 0;
        ry = 0;
        break;
    }
    out[0] = rx;
    out[1] = ry;
    return out;
}

typedef double(__cdecl *W10_8FmodFn)(double, double);
typedef double(__cdecl *W10_8FabsFn)(double);

// FUNCTION: HGSIM 0x1008eaaf
int32_t *__cdecl Pane_AngleToEdge(const ScreenRect *rect, float angle, int32_t *out)
{
    int32_t centre[2];
    uint32_t mode = 0;
    float a, s, c;

    a = (float)hg_fmod(hg_fmod((double)angle, 360.0) +
                                                   g_render360B, 360.0);
    /* sar, not a division: rounds down */
    centre[0] = (int32_t)((uint32_t)rect->right - (uint32_t)rect->left + 1u) >> 1;
    centre[1] = (int32_t)((uint32_t)rect->bottom - (uint32_t)rect->top + 1u) >> 1;
    if (a >= g_render90 && !(a > g_render270))
        mode |= 1;
    if (!(a > g_render180))
        mode |= 2;
    s = Math_SinTable(a + g_render90);
    c = Math_SinTable(a);
    c = c * g_camera->aspect.f32;
    if (!((float)hg_fabs((double)s) >= g_renderTinyB))
        mode |= 4;
    return Pane_EdgePoint(rect, centre, mode, Math_AtanTable(c, -s), out);
}

typedef int32_t(__cdecl *W10_8FontFn)(void *font);
typedef int32_t(__cdecl *W10_8WidthFn)(void *font, int ch);
typedef void(__cdecl *W10_8TextFn)(const int32_t *pane, int32_t x, int32_t y, void *font, const char *text,
                                     void *colours);
