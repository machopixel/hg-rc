#include "render_clip_2.h"
#include "../data/modelobject.h"
#include "../data/matrix.h"
#include "../data/pointlight.h"
#include "../data/units.h"
#include "../hud/render_submit.h"
#include "../util/access.h"
#include "../data/vertex.h"
#include "../util/x87_less.h"
#include "sky_load.h"
#include "../data/view.h"
#include "../data/pool.h"
#include "../data/renderstate.h"
#include "routes.h"
#include "../data/hud9.h"
#include "../data/records9.h"

#define MAX_POLY 255

typedef void(__cdecl *DrawFn)(unsigned count, void *vertices, int mode);

/* a * m[i0] + b * m[i1] + c * m[i2] */
static float Dot3(const Mat34 *m, int i0, int i1, int i2, float a, float b, float c)
{
    return (float)((double)a * (double)m->m[i0].f32 + (double)b * (double)m->m[i1].f32 + (double)c * (double)m->m[i2].f32);
}

// FUNCTION: HGSIM 0x1005874a
void __cdecl Light_Transform(const void *matrix)
{
    const Mat34 *m = MAT34(matrix);
    float tx = m->m[9].f32;
    float ty = m->m[10].f32;
    float tz = m->m[11].f32;
    float x, y, z;
    PointLight *node;

    g_lighting.viewX = g_lighting.rotVector[1];
    g_lighting.viewY = g_lighting.rotVector[2];
    g_lighting.viewZ = g_lighting.rotVector[0];
    if (g_lighting.rotNoTranslate == 0) {
        g_lighting.viewX = (float)((double)g_lighting.viewX - (double)tx);
        g_lighting.viewY = (float)((double)g_lighting.viewY - (double)ty);
        g_lighting.viewZ = (float)((double)g_lighting.viewZ - (double)tz);
    }
    x = Dot3(m, 0, 3, 6, g_lighting.viewX, g_lighting.viewY, g_lighting.viewZ);
    y = Dot3(m, 1, 4, 7, g_lighting.viewX, g_lighting.viewY, g_lighting.viewZ);
    z = Dot3(m, 2, 5, 8, g_lighting.viewX, g_lighting.viewY, g_lighting.viewZ);
    g_lighting.viewX = x;
    g_lighting.viewY = y;
    g_lighting.viewZ = z;
    /* 1.2 (0x1004b44a): SKYGND.PAR's two coloured lights' directions into the camera's frame too (no origin) */
    g_w33Light1Cam[0] = Dot3(m, 0, 3, 6, g_w33Light1Dir[0], g_w33Light1Dir[1], g_w33Light1Dir[2]);
    g_w33Light1Cam[1] = Dot3(m, 1, 4, 7, g_w33Light1Dir[0], g_w33Light1Dir[1], g_w33Light1Dir[2]);
    g_w33Light1Cam[2] = Dot3(m, 2, 5, 8, g_w33Light1Dir[0], g_w33Light1Dir[1], g_w33Light1Dir[2]);
    g_w33Light2Cam[0] = Dot3(m, 0, 3, 6, g_w33Light2Dir[0], g_w33Light2Dir[1], g_w33Light2Dir[2]);
    g_w33Light2Cam[1] = Dot3(m, 1, 4, 7, g_w33Light2Dir[0], g_w33Light2Dir[1], g_w33Light2Dir[2]);
    g_w33Light2Cam[2] = Dot3(m, 2, 5, 8, g_w33Light2Dir[0], g_w33Light2Dir[1], g_w33Light2Dir[2]);
    for (node = g_lighting.list; node != 0; node = node->next) {
        float dx = (float)((double)node->p.pos[0].f32 - (double)tx);
        float dy = (float)((double)node->p.pos[1].f32 - (double)ty);
        float dz = (float)((double)node->p.pos[2].f32 - (double)tz);

        node->p.local[0] = Dot3(m, 0, 3, 6, dx, dy, dz);
        node->p.local[1] = Dot3(m, 1, 4, 7, dx, dy, dz);
        node->p.local[2] = Dot3(m, 2, 5, 8, dx, dy, dz);
    }
    *(uint32_t *)&g_lighting.originX = m->m[9].u32;
    *(uint32_t *)&g_lighting.originY = m->m[10].u32;
    *(uint32_t *)&g_lighting.originZ = m->m[11].u32;
}

// FUNCTION: HGSIM 0x1008fdd7
int __cdecl Render_SphereVisible(const void *object)
{
    const ModelObject *obj = object;
    float radius, dx, dy, dz, depth, side;
    uint32_t bits;

    if ((obj->flags.u16 & 0x1000) != 0)
        return 1;
    radius = obj->bounds[0].radius.f32;
    dx = (float)((double)obj->bounds[0].world[0].f32 - (double)g_viewProj.pos[1]);
    dy = (float)((double)obj->bounds[0].world[1].f32 - (double)g_viewProj.pos[0]);
    dz = (float)((double)obj->bounds[0].world[2].f32 - (double)g_viewProj.pos[2]);
    depth = (float)((double)dx * (double)g_viewProj.matrix[6] + (double)dy * (double)g_viewProj.matrix[7] + (double)dz * (double)g_viewProj.matrix[8]);
    g_objectDepth = depth;
    if (X87_LessOrUnordered((double)depth + (double)radius, (double)g_viewProj.nearZ))
        return 4;
    if ((double)depth - (double)radius > (double)g_viewProj.farZ)
        return 5;
    side = (float)((double)dx * (double)g_viewProj.matrix[0] + (double)dy * (double)g_viewProj.matrix[1] + (double)dz * (double)g_viewProj.matrix[2]);
    bits = *(uint32_t *)&side;
    if ((bits & 0x80000000u) == 0)
        side = (float)((double)side - (double)g_insetProjection.xLow);
    else
        side = (float)((double)g_insetProjection.xHigh - (double)side);
    if ((double)side > (double)radius)
        return 6;
    side = (float)((double)dx * (double)g_viewProj.matrix[3] + (double)dy * (double)g_viewProj.matrix[4] + (double)dz * (double)g_viewProj.matrix[5]);
    bits = *(uint32_t *)&side;
    if ((bits & 0x80000000u) == 0)
        side = (float)((double)side - (double)g_insetProjection.yHigh);
    else
        side = (float)((double)g_insetProjection.yLow - (double)side);
    if ((double)side > (double)radius)
        return 7;
    return 0;
}

// FUNCTION: HGSIM 0x1009b47d
int __cdecl Render_UnitHidden(const void *object)
{
    const ModelObject *obj = object;
    int result = 0;

    if ((obj->flags2 & 0xf00) == 0x100) {
        result = (UNIT(obj->level)->flags.s16 & 0x16) != 0;
    } else {
        uint32_t kind = obj->flags2 & 0xf0u;

        if (kind == 0x30 || kind == 0x70)
            result = 1;
    }
    if (result == 0)
        result = Render_SphereVisible(obj);
    return result;
}

// FUNCTION: HGSIM 0x100ad5b7
void __cdecl Render_ClipSquare(float x, float y, float z, float half)
{
    SceneVertex scene[4];
    DrawVertex out[MAX_POLY];
    SceneVertex *v = scene;
    unsigned n;
    unsigned i;

    v->world[0].f32 = (float)((double)x - (double)half);
    v->world[2].f32 = (float)((double)z + (double)half);
    v->world[1].f32 = y;
    v->uv[0].u32 = 0;
    v->uv[1].u32 = 0;
    v->proj = 0;
    v++;
    v->world[0].f32 = (float)((double)x + (double)half);
    v->world[2].f32 = (float)((double)z + (double)half);
    v->world[1].f32 = y;
    v->uv[0].u32 = 0;
    v->uv[1].u32 = 0;
    v->proj = 0;
    v++;
    v->world[0].f32 = (float)((double)x + (double)half);
    v->world[2].f32 = (float)((double)z - (double)half);
    v->world[1].f32 = y;
    v->uv[0].u32 = 0;
    v->uv[1].u32 = 0;
    v->proj = 0;
    v++;
    v->world[0].f32 = (float)((double)x - (double)half);
    v->world[2].f32 = (float)((double)z - (double)half);
    v->world[1].f32 = y;
    v->uv[0].u32 = 0;
    v->uv[1].u32 = 0;
    v->proj = 0;
    n = Render_ClipPolygon(scene, 4, g_camera->nearRange.u32, g_camera->farPlane.u32);
    if (n >= 3) {
        ProjVertex *const *list = g_projList;
        DrawVertex *o = out;

        for (i = 0; i < n; i++, o++) {
            const ProjVertex *p = list[i];

            o->x.f32 = (float)p->screenX;
            o->y.f32 = (float)p->screenY;
            o->z.u32 = p->cam[2].u32;
            o->rhw.u32 = 0x3f800000u;
            o->u.u32 = 0x3f800000u;
            o->v.u32 = 0x3f800000u;
            o->light = 0xf0;
            o->colour.u32 = (uint32_t)Render_FogLevel(p->cam[2].f32, y) << 24;
        }
        Render_PolyDriver((int32_t)n, out, 0xf0);
    }
}
