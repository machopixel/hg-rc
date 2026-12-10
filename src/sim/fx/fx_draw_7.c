#include <string.h>
#include "../data/vertex.h"
#include "../render/render_draw_2.h"
#include "../render/render_modes.h"
#include "../hud/render_submit.h"
#include "../render/render_defs.h"
#include <stdint.h>
#include "../util/access.h"
#include "../gear/obj_tree.h"
#include "../util/util.h"
#include "../view/view.h"
#include "../view/mat3x4_invert.h"
#include "../render/plugindisp_refresh.h"
#include "../render/render_screen.h"
#include "../render/mat3_mul.h"
#include "../ai/segment_compute.h"
#include "../debug/debug_text.h"
#include "../world/node_set_3.h"
#include "../render/render_take.h"
#include "../world/node_clear.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw_2.h"
#include "../hud/gfx_draw.h"
#include "../data/world.h"
#include "../data/hud.h"
#include "../data/scene.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../render/plugin.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "fx_draw_7.h"

typedef float HG_MAY_ALIAS w22pf;


/* x87 fadd of two floats then fstp to float: the sum is rounded once */
static float W22p_Add(int32_t r, float f)
{
    return (float)((double)r + (double)f);
}

// FUNCTION: HGSIM 0x1009fada
void __cdecl Fx_DrawSparkRing(int32_t count, DrawVertex verts[])
{
    DrawVertex spark[8];
    uint32_t tex[2];
    float xmin = 3.4028235e38f, xmax = -3.4028235e38f, ymin = 3.4028235e38f, ymax = -3.4028235e38f;
    int32_t cx, cy, i, j;
    const DrawVertex *v = verts, *base;
    DrawVertex *out;

    memset(spark, 0, sizeof(spark));
    for (i = 0; i < count; i++, v++) {
        if (!(v->x.f32 >= xmin))       /* fcomp / test ah, 1: less, or unordered */
            xmin = v->x.f32;
        if (v->x.f32 > xmax)
            xmax = v->x.f32;
        if (!(v->y.f32 >= ymin))
            ymin = v->y.f32;
        if (v->y.f32 > ymax)
            ymax = v->y.f32;
    }
    cx = Render_Ftol((double)xmax + (double)xmin) >> 1;
    cy = Render_Ftol((double)ymax + (double)ymin) >> 1;
    out = spark;
    for (i = 0; i < 2; i++) {
        base = &verts[(int32_t)(g_skyVertexTurn + (uint32_t)i) % count];
        for (j = 0; j < 4; j++, out++) {
            if (Rand_Mod(100) < 0x32) {
                out->colour.b[0] = 0;
                out->colour.b[1] = 0;
            } else {
                out->colour.b[0] = 0xff;
                out->colour.b[1] = 0xff;
            }
            out->colour.b[2] = 0xff;
            out->light = 0xff;
            out->specular = 0xff000000u;
            out->z.u32 = base->z.u32;
            out->rhw.u32 = base->rhw.u32;
            out->u.u32 = base->u.u32;
            out->v.u32 = base->v.u32;
            if (j == 0) {
                out->x.f32 = W22p_Add(Rand_Mod(2), (float)cx);
                out->y.f32 = W22p_Add(Rand_Mod(2), (float)cy);
            } else {
                out->x.f32 = W22p_Add(Rand_Mod(5), base->x.f32);
                out->y.f32 = W22p_Add(Rand_Mod(5), base->y.f32);
            }
        }
    }
    tex[0] = 0;
    tex[1] = 0x40;
    Plugin_Render(RENDER_LINES_FLAT, ((uint8_t *)&g_screen.lineSurface), spark, 8, tex);
    g_skyVertexTurn += 1;
}
