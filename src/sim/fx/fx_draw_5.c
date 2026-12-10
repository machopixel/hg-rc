#include <string.h>
#include "../data/vertex.h"
#include "../fx/fx_switch.h"
#include "../data/scenenode.h"

#include "../render/render_draw_2.h"
#include "../hud/render_submit.h"
#include "../render/render_clip_2.h"
#include "../world/node_set_3.h"
#include "palette_load.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../view/detail.h"
#include "../data/scene.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "fx_draw_5.h"
#include "../view/view_transform.h"

typedef float HG_MAY_ALIAS w22f;


typedef int(__cdecl *W22DriverFn)(int32_t count, void *verts, uint32_t flags);

/* x87: an integer plus a float, rounded once to float */
static float W22_AddI(int32_t i, float f)
{
    return (float)((double)i + (double)f);
}

// FUNCTION: HGSIM 0x100945b8
int __cdecl Fx_DrawBurst(FxPtr obj)
{
    /* the four plugin vertices: z (+8) and the fields 0x1009ef50 refills are never written by the original, which
       hands over stack leftovers: 0 here, z included */
    DrawVertex v[4];
    float base[3], scale[3], x, y, z, s;
    int32_t i, size, a;
    uint32_t colour = 0xf0;

    if (obj == 0)
        return 0;
    memset(v, 0, sizeof(v));
    Node_GetPosition(NPTR((obj->node)), (uint32_t *)(&base[0]), (uint32_t *)(&base[1]), (uint32_t *)(&base[2]));
    scale[0] = (float)((double)obj->vel[0].f32 / (double)g_renderTen);
    scale[1] = (float)((double)obj->vel[1].f32 / (double)g_renderTen);
    scale[2] = (float)((double)obj->vel[2].f32 / (double)g_renderTen);
    (void)scale;
    for (i = 0; i < 0x10; i++) {
        x = (float)((double)obj->points[i].pos[0].f32 + (double)base[0]);
        y = (float)((double)obj->points[i].pos[1].f32 + (double)base[1]);
        z = (float)((double)obj->points[i].pos[2].f32 + (double)base[2]);
        if (View_TransformPoint(&x, &y, &z) == 0)
            continue;
        size = Render_Ftol((double)(int32_t)(obj->size.u32 * 0x7d0u) / (double)z);
        if (size < 1)
            size = 1;
        {
            int32_t c = (int32_t)g_palette[colour];

            v[0].colour.b[0] = (uint8_t)(c >> 16);
            v[0].colour.b[1] = (uint8_t)(c >> 8);
            v[0].colour.b[2] = (uint8_t)c;
        }
        s = (float)((double)g_renderOne / (double)z);
        /* v3 (x, y), v2 (x + size, y), v1 (x + size, y + size), v0 (x, y + size) */
        v[3].x.f32 = x;
        v[3].y.f32 = y;
        v[2].x.f32 = W22_AddI(size, x);
        v[2].y.f32 = y;
        v[1].x.f32 = W22_AddI(size, x);
        v[1].y.f32 = W22_AddI(size, y);
        v[0].x.f32 = x;
        v[0].y.f32 = W22_AddI(size, y);
        for (a = 0; a < 4; a++) {
            v[a].light = 0xf;
            v[a].u.u32 = 0;
            v[a].v.u32 = 0x3f800000u;
            v[a].rhw.f32 = s;
        }
        Render_PolyDriver(4, v, colour);
    }
    return 1;
}

/* the quad of a spark: v3 (x, y), v2 (x + size, y), v1 (x + size, y + size), v0 (x, y + size); light 0xf, u 0,
   v 1.0, the given 1/z; z (+8) and the colour / +0x18 fields are left as they are (0 at entry) */
static void W22_SparkQuad(DrawVertex v[4], float x, float y, int32_t size, float rhw)
{
    int32_t a;

    v[3].x.f32 = x;
    v[3].y.f32 = y;
    v[2].x.f32 = W22_AddI(size, x);
    v[2].y.f32 = y;
    v[1].x.f32 = W22_AddI(size, x);
    v[1].y.f32 = W22_AddI(size, y);
    v[0].x.f32 = x;
    v[0].y.f32 = W22_AddI(size, y);
    for (a = 0; a < 4; a++) {
        v[a].light = 0xf;
        v[a].u.u32 = 0;
        v[a].v.u32 = 0x3f800000u;
        v[a].rhw.f32 = rhw;
    }
}

// FUNCTION: HGSIM 0x1009353e
int __cdecl Fx_DrawFountain(FxPtr obj)
{
    /* z (+8) of the four plugin vertices: 0 (the original never writes it) */
    DrawVertex v[4];
    float base[3], zero, x, y, z;
    int32_t i, size;
    uint32_t colour;

    if (obj == 0)
        return 0;
    memset(v, 0, sizeof(v));
    Node_GetPosition(NPTR((obj->node)), (uint32_t *)(&base[0]), (uint32_t *)(&base[1]), (uint32_t *)(&base[2]));
    colour = obj->colour.u32;
    zero = 0;
    z = base[2];
    View_TransformPoint(&zero, &zero, &z);     /* the original projects a point with x and y in one local; unused */
    for (i = 0; i < 0x10; i++) {
        FxParticle *p = &obj->points[i];

        p->pos[0].f32 = (float)((double)p->pos[0].f32 + (double)p->vel[0].f32);
        p->pos[1].f32 = (float)((double)p->pos[1].f32 + (double)p->vel[1].f32);
        p->pos[2].f32 = (float)((double)p->pos[2].f32 + (double)p->vel[2].f32);
        x = (float)((double)base[0] + (double)p->pos[0].f32);
        y = (float)((double)base[1] + (double)p->pos[1].f32);
        z = (float)((double)base[2] + (double)p->pos[2].f32);
        if (View_TransformPoint(&x, &y, &z) == 0)
            continue;
        size = Render_Ftol((double)(int32_t)(obj->size.u32 * 0x7d0u) / (double)z);
        if (size < 1)
            size = 1;
        W22_SparkQuad(v, x, y, size, 1.0f);
        Render_PolyDriver(4, v, colour);
    }
    return 1;
}

/* one beam quad: v3 = B + (sx, sy) * near, v2 = A + (sx, sy) * near, v1 = A + (sx, sy) * far, v0 = B + (sx, sy) *
   far, where near / far are offsets (0 means the point itself); light 0xff, 1/z 1.0, u 0, v 1.0 */
static void W22_BeamQuad(DrawVertex v[4], const float *a, const float *b, int sx, int sy, const w22f *nearOff,
                         const w22f *farOff)
{
    int k;

    v[3].x.f32 = sx && nearOff ? (float)((double)b[0] + (double)*nearOff) : b[0];
    v[3].y.f32 = sy && nearOff ? (float)((double)b[1] + (double)*nearOff) : b[1];
    v[2].x.f32 = sx && nearOff ? (float)((double)a[0] + (double)*nearOff) : a[0];
    v[2].y.f32 = sy && nearOff ? (float)((double)a[1] + (double)*nearOff) : a[1];
    v[1].x.f32 = sx && farOff ? (float)((double)a[0] + (double)*farOff) : a[0];
    v[1].y.f32 = sy && farOff ? (float)((double)a[1] + (double)*farOff) : a[1];
    v[0].x.f32 = sx && farOff ? (float)((double)b[0] + (double)*farOff) : b[0];
    v[0].y.f32 = sy && farOff ? (float)((double)b[1] + (double)*farOff) : b[1];
    for (k = 0; k < 4; k++) {
        v[k].rhw.u32 = 0x3f800000u;
        v[k].light = 0xff;
        v[k].u.u32 = 0;
        v[k].v.u32 = 0x3f800000u;
    }
}

static int W22_Beam(FxPtr obj)
{
    /* z (+8) of the four plugin vertices: 0 (the original never writes it) */
    DrawVertex v[4];
    float a[3], b[3], dx, dy;
    int sx, sy;

    if (obj == 0)
        return 0;
    memset(v, 0, sizeof(v));
    a[0] = obj->points[0].pos[0].f32;
    a[1] = obj->points[0].pos[1].f32;
    a[2] = obj->points[0].pos[2].f32;
    b[0] = obj->points[0].vel[0].f32;
    b[1] = obj->points[0].vel[1].f32;
    b[2] = obj->points[0].vel[2].f32;
    View_TransformPoint(&a[0], &a[1], &a[2]);
    View_TransformPoint(&b[0], &b[1], &b[2]);
    dx = (float)((double)a[0] - (double)b[0]);
    dy = (float)((double)a[1] - (double)b[1]);
    if (!(dx >= g_renderZeroB))      /* test ah, 1: less, or unordered */
        dx = -dx;
    if (!(dy >= g_renderZeroB))
        dy = -dy;
    if (dx > dy) {                  /* a beam wider than high: thickened in y */
        sx = 0;
        sy = 1;
    } else if (!(dx >= dy)) {       /* higher than wide: in x */
        sx = 1;
        sy = 0;
    } else {                        /* diagonal: both */
        sx = 1;
        sy = 1;
    }
    W22_BeamQuad(v, a, b, sx, sy, &g_render5, 0);
    Render_PolyDriver(4, v, (uint32_t)((int32_t)obj->colour.u32 >> 1));
    W22_BeamQuad(v, a, b, sx, sy, &g_renderThree, &g_renderTwoC);
    Render_PolyDriver(4, v, obj->colour.u32);
    return 1;
}

// FUNCTION: HGSIM 0x100918e6
int __cdecl Fx_DrawBeam(FxPtr obj)
{
    return W22_Beam(obj);
}

// FUNCTION: HGSIM 0x1009221d
int __cdecl Fx_DrawBeamB(FxPtr obj)
{
    return W22_Beam(obj);
}
