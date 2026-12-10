#include "render_clip_3.h"
#include "../hud/render_submit.h"
#include "render_clip_2.h"
#include "render_take.h"
#include "../util/access.h"
#include "../data/vertex.h"
#include "../world/bits_of.h"
#include "../util/util.h"
#include "node_set.h"
#include "../world/node_set_2.h"
#include "render_draw.h"
#include "../fx/palette_load.h"
#include "../data/scene.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "routes.h"

typedef void(__cdecl *W7oDriverPolyFn)(uint32_t count, void *vertices, uint32_t flags);
#define DRIVER_POLY(n, v, f) Render_PolyDriver((int32_t)(n), (v), (f))
#define ONE 0x3f800000u

// FUNCTION: HGSIM 0x10089907
void __cdecl Render_DrawGroundSquare(float x, uint32_t y, float z, float s, uint32_t flags)
{
    /* corners in the original's order: (x - s, z + s), (x + s, z + s), (x + s, z - s), (x - s, z - s) */
    static const signed char corner[4][2] = { { -1, 1 }, { 1, 1 }, { 1, -1 }, { -1, -1 } };
    SceneVertex scene[4];
    DrawVertex out[16];
    unsigned n, i;

    for (i = 0; i < 4; i++) {
        SceneVertex *v = &scene[i];

        v->world[0].f32 = (float)(corner[i][0] < 0 ? (double)x - (double)s : (double)x + (double)s);
        v->world[2].f32 = (float)(corner[i][1] < 0 ? (double)z - (double)s : (double)z + (double)s);
        v->world[1].u32 = y;
        v->uv[0].u32 = 0;
        v->uv[1].u32 = 0;
        v->proj = 0;
    }
    n = Render_ClipPolygon(scene, 4, g_camera->nearRange.u32, 0x49742400u);     /* far = 1e6 */
    if (n < 3)
        return;
    for (i = 0; i < n; i++) {
        const ProjVertex *pv = g_projList[i];
        DrawVertex *v = &out[i];

        v->x.f32 = (float)pv->screenX;
        v->y.f32 = (float)pv->screenY;
        v->z.u32 = pv->cam[2].u32;
        v->rhw.u32 = ONE;
        v->u.u32 = ONE;
        v->v.u32 = ONE;
        v->light = 0;
        v->colour.u32 = 0xff;
    }
    DRIVER_POLY(n, out, flags | 0xa000);
}

/* The fields the edge clippers interpolate. */
struct EdgeEnd {
    float x, y, z, a, b, f, c, d, e;    /* +0, +4, +8, +0x20, +0x24, +0x2c, +0x30, +0x34, +0x38 */
};

static void LoadEnd(struct EdgeEnd *v, const void *vertex)
{
    const ProjVertex *p = vertex;

    v->x = p->cam[0].f32;
    v->y = p->cam[1].f32;
    v->z = p->cam[2].f32;
    v->a = p->uv[0].f32;
    v->b = p->uv[1].f32;
    v->c = p->normal[0].f32;
    v->d = p->normal[1].f32;
    v->e = p->normal[2].f32;
    v->f = p->height.f32;
}

/* (to - from) * t / d + from (near plane) */
static float LerpDiv(float from, float to, float t, float d)
{
    return (float)(((double)to - (double)from) * (double)t / (double)d + (double)from);
}

/* (to - from) * t * k + from (far plane) */
static float LerpMul(float from, float to, float t, float k)
{
    return (float)(((double)to - (double)from) * (double)t * (double)k + (double)from);
}

// FUNCTION: HGSIM 0x100a5d38
ProjVertex *__cdecl Render_ClipEdgeNear(SceneVertex *a, const uint32_t *screenA, SceneVertex *b, const uint32_t *screenB)
{
    struct EdgeEnd p, q;
    ProjVertex *r;

    LoadEnd(&p, Render_TakeVertex(a, screenA));
    LoadEnd(&q, Render_TakeVertex(b, screenB));
    if (!(q.z > p.z)) {
        double dd = (double)p.z - (double)q.z;     /* the C library call gets the unrounded difference */
        float d = (float)dd;

        if (W7O_CALL_100fcb70_R(dd) >= (double)g_renderTinyD) {
            float t = (float)((double)g_viewProj.nearZ - (double)q.z);

            p.x = LerpDiv(q.x, p.x, t, d);
            p.y = LerpDiv(q.y, p.y, t, d);
            p.a = LerpDiv(q.a, p.a, t, d);
            p.b = LerpDiv(q.b, p.b, t, d);
            p.f = LerpDiv(q.f, p.f, t, d);
            p.c = LerpDiv(q.c, p.c, t, d);
            p.d = LerpDiv(q.d, p.d, t, d);
            p.e = LerpDiv(q.e, p.e, t, d);
        }
    } else {
        double dd = (double)q.z - (double)p.z;
        float d = (float)dd;

        if (W7O_CALL_100fcb70_R(dd) >= (double)g_renderTinyD) {
            float t = (float)((double)g_viewProj.nearZ - (double)p.z);

            p.x = LerpDiv(p.x, q.x, t, d);
            p.y = LerpDiv(p.y, q.y, t, d);
            p.f = LerpDiv(p.f, q.f, t, d);
            p.a = LerpDiv(p.a, q.a, t, d);
            p.b = LerpDiv(p.b, q.b, t, d);
            p.c = LerpDiv(p.c, q.c, t, d);
            p.d = LerpDiv(p.d, q.d, t, d);
            p.e = LerpDiv(p.e, q.e, t, d);
        }
    }
    r = Poly_PopBlock();
    r->cam[0].f32 = p.x;
    r->cam[1].f32 = p.y;
    r->cam[2].u32 = *(uint32_t *)&g_viewProj.nearZ;
    r->uv[0].f32 = p.a;
    r->uv[1].f32 = p.b;
    r->normal[0].f32 = p.c;
    r->normal[1].f32 = p.d;
    r->normal[2].f32 = p.e;
    r->height.f32 = p.f;
    return r;
}

// FUNCTION: HGSIM 0x100a6022
ProjVertex *__cdecl Render_ClipEdgeFar(SceneVertex *a, SceneVertex *b)
{
    struct EdgeEnd p, q;
    ProjVertex *r;

    LoadEnd(&p, Render_TakeVertexFor(a));
    LoadEnd(&q, Render_TakeVertexFor(b));
    if (!(q.z > p.z)) {
        double dd = (double)p.z - (double)q.z;
        float d = (float)dd;

        if (W7O_CALL_100fcb70_R(dd) >= (double)g_renderTinyD) {
            float k = (float)((double)g_renderOneC / (double)d);
            float t = (float)((double)g_viewProj.farZ - (double)q.z);

            p.x = LerpMul(q.x, p.x, t, k);
            p.y = LerpMul(q.y, p.y, t, k);
            p.a = LerpMul(q.a, p.a, t, k);
            p.b = LerpMul(q.b, p.b, t, k);
            p.c = LerpMul(q.c, p.c, t, k);
            p.d = LerpMul(q.d, p.d, t, k);
            p.e = LerpMul(q.e, p.e, t, k);
        }
    } else {
        double dd = (double)q.z - (double)p.z;
        float d = (float)dd;

        if (W7O_CALL_100fcb70_R(dd) >= (double)g_renderTinyD) {
            float k = (float)((double)g_renderOneC / (double)d);
            float t = (float)((double)g_viewProj.farZ - (double)p.z);

            p.x = LerpMul(p.x, q.x, t, k);
            p.y = LerpMul(p.y, q.y, t, k);
            p.a = LerpMul(p.a, q.a, t, k);
            p.b = LerpMul(p.b, q.b, t, k);
            p.c = LerpMul(p.c, q.c, t, k);
            p.d = LerpMul(p.d, q.d, t, k);
            p.e = LerpMul(p.e, q.e, t, k);
        }
    }
    r = Poly_PopBlock();
    r->cam[0].f32 = p.x;
    r->cam[1].f32 = p.y;
    r->cam[2].u32 = *(uint32_t *)&g_viewProj.farZ;
    r->uv[0].f32 = p.a;
    r->uv[1].f32 = p.b;
    r->normal[0].f32 = p.c;
    r->normal[1].f32 = p.d;
    r->normal[2].f32 = p.e;
    return r;
}
