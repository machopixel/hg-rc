#include <string.h>
#include "render_take.h"
#include "render_clip_3.h"
#include "../world/node_world.h"
#include "../hud/render_submit.h"
#include "render_clip_2.h"
#include "../data/vertex.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "render_clip_5.h"
#include "render_project.h"


/* Pool vertices, list of projected vertices and its state. */
#define LIST_OK g_projOk
#define LIST_COUNT ((int32_t)g_projCount)

typedef void *(__cdecl *VertexFn)(void *);
typedef void *(__cdecl *EdgeFn)(void *, void *);
/* the original reaches these three through the DLL's jump table (0x1000110e, 0x10001a64, 0x1000222f) */
#define CLIP_NEAR_EDGE(a, b) Render_ClipEdgeNearCall((a), (b))
#define CLIP_FAR_EDGE Render_ClipEdgeFar
#define TRANSFORM_VERTEX Render_TakeVertexFor

// FUNCTION: HGSIM 0x100a62c4
ProjVertex *__cdecl Render_ProjectVertex(ProjVertex *vertex)
{
    ProjVertex *p = vertex;
    unsigned char clip = 0;

    if ((p->flags & 1) == 0) {
        float scale = g_renderOneC / p->cam[2].f32;
        int32_t x = (int32_t)((uint32_t)Render_Ftol((double)p->cam[0].f32 * (double)scale) + g_viewProj.centreX);
        int32_t y;

        p->screenX = x;
        if (x > (int32_t)g_viewProj.clipRight)
            clip |= 2;
        if (x < (int32_t)g_viewProj.clipLeft)
            clip |= 1;
        y = (int32_t)(g_viewProj.centreY - (uint32_t)Render_Ftol((double)p->cam[1].f32 * (double)scale));
        p->screenY = y;
        if (y > (int32_t)g_viewProj.clipBottom)
            clip |= 8;
        if (y < (int32_t)g_viewProj.clipTop)
            clip |= 4;
        p->clip = clip;
        p->flags |= 1;
        g_vertexProjCount++;
    } else {
        clip = p->clip;
    }
    g_polyDraw.projClipOr |= clip;
    g_polyDraw.projClipAnd &= clip;
    if (LIST_COUNT >= 0xff) {
        LIST_OK = 0;
    } else {
        g_projList[LIST_COUNT] = p;
        g_projCount = (uint32_t)(int32_t)((int32_t)g_projCount + 1);
    }
    return vertex;
}

/* Projects the vertex the edge clipper returned. */
static void ProjectResult(ProjVertex *v)
{
    Render_ProjectVertexSubpixel(v);
}

// FUNCTION: HGSIM 0x100a0512
unsigned __cdecl Render_ClipPolygon(SceneVertex *verts, unsigned count, uint32_t nearBits, uint32_t farBits)
{
    const float *m = g_viewProj.clipRows;
    uint32_t savedNear, savedFar;
    SceneVertex *cur, *last;
    unsigned i;
    float far;

    memcpy(&far, &farBits, sizeof far);
    if (LIST_OK == 0)
        return 0;
    g_projCount = (uint32_t)(int32_t)(0);
    savedNear = *(uint32_t *)&g_viewProj.nearZ;
    savedFar = *(uint32_t *)&g_viewProj.farZ;
    *(uint32_t *)&g_viewProj.nearZ = nearBits;
    *(uint32_t *)&g_viewProj.farZ = farBits;

    for (i = 0, cur = verts; i < count; i++, cur++) {
        float *x = &cur->cam[0].f32, *y = &cur->cam[1].f32, *z = &cur->cam[2].f32;
        double dx, dy, dz;

        *x = cur->world[0].f32 - g_viewProj.pos[1];
        *y = cur->world[1].f32 - g_viewProj.pos[0];
        *z = cur->world[2].f32 - g_viewProj.pos[2];
        dx = *x;
        dy = *y;
        dz = *z;
        *x = (float)((dx * m[0] + dy * m[1]) + dz * m[2]);
        *y = (float)((dx * m[3] + dy * m[4]) + dz * m[5]);
        *z = (float)((dx * m[6] + dy * m[7]) + dz * m[8]);

        if (!(*z > g_viewProj.nearZ))
            cur->clip = 1;
        else if (far > g_renderZeroD && *z >= g_viewProj.farZ)
            cur->clip = 2;
        else
            cur->clip = 0;
    }

    cur = verts;
    last = &verts[count - 1];
    for (i = 0; i < count && LIST_OK != 0; i++) {
        if (last->clip != cur->clip) {
            if (cur->clip == 0) {
                ProjectResult(last->clip == 1 ? CLIP_NEAR_EDGE(last, cur) : CLIP_FAR_EDGE(last, cur));
            } else if (last->clip == 0) {
                ProjectResult(cur->clip == 1 ? CLIP_NEAR_EDGE(last, cur) : CLIP_FAR_EDGE(last, cur));
            } else if (last->cam[2].f32 > cur->cam[2].f32) {
                ProjectResult(CLIP_FAR_EDGE(last, cur));
                ProjectResult(CLIP_NEAR_EDGE(last, cur));
            } else {
                ProjectResult(CLIP_NEAR_EDGE(last, cur));
                ProjectResult(CLIP_FAR_EDGE(last, cur));
            }
        }
        if (cur->clip == 0) {
            ProjVertex *r = TRANSFORM_VERTEX(cur);

            if (LIST_OK != 0)
                ProjectResult(r);
        }
        last = cur;
        cur++;
    }
    *(uint32_t *)&g_viewProj.nearZ = savedNear;
    *(uint32_t *)&g_viewProj.farZ = savedFar;
    return LIST_OK != 0 ? (unsigned)LIST_COUNT : 0;
}

// FUNCTION: HGSIM 0x10058c3e
int __cdecl Render_FogLevel(float z, float arg)
{
    float fog = Render_FogFactor_10058ac2(z, arg);

    return Render_Ftol((double)fog * (double)g_fogFactor);
}
