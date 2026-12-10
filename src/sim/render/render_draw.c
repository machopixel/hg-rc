#include "render_draw.h"
#include "../data/drawsort.h"
#include "../data/mesh.h"
#include "../data/vertex.h"
#include "render_take.h"
#include "render_clip_3.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "light_set_2.h"
#include "../world/node_world.h"
#include "../world/str_compare.h"
#include "../data/scene.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "routes.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "render_clip_5.h"
static const float g_renderZeroF = 0.0f;  /* (was 0x1012ba80) */
static const float g_render268435456 = 268435456.0f;  /* (was 0x1012ba84) */

#define W18P_VERT(verts, idx) (verts + *(idx))


/* the renderer's vertex callback [0x1014cb44] */
static void W18P_Out(ProjVertex *vertex)
{
    Render_VertexProject(vertex);
}

/* the camera-space position +0x20..+0x28 of a vertex and its near / far bits, once per frame (+0x30 bit 4) */
static void W18P_Transform(SceneVertex *v)
{
    float x, y, z;
    uint8_t bits = 0;

    g_polyDraw.projVertexTotal += 1;
    v->cam[0].f32 = (float)((double)v->world[0].f32 - g_viewProj.pos[1]);
    v->cam[1].f32 = (float)((double)v->world[1].f32 - g_viewProj.pos[0]);
    v->cam[2].f32 = (float)((double)v->world[2].f32 - g_viewProj.pos[2]);
    x = v->cam[0].f32;
    y = v->cam[1].f32;
    z = v->cam[2].f32;
    v->cam[0].f32 = (float)(((double)x * g_viewProj.clipRows[0] + (double)y * g_viewProj.clipRows[1]) + (double)z * g_viewProj.clipRows[2]);
    v->cam[1].f32 = (float)(((double)x * g_viewProj.clipRows[3] + (double)y * g_viewProj.clipRows[4]) + (double)z * g_viewProj.clipRows[5]);
    v->cam[2].f32 = (float)(((double)x * g_viewProj.clipRow2[0] + (double)y * g_viewProj.clipRow2[1]) + (double)z * g_viewProj.clipRow2[2]);
    z = v->cam[2].f32;
    v->clip |= 4;
    if (!((double)z >= (double)g_viewProj.nearZ))
        bits |= 1;
    else if ((double)z > (double)g_viewProj.farZ)
        bits |= 2;
    v->clip = (uint8_t)((v->clip & 0xfc) | bits);
}

/* the depth of the vertex list 0x101c76a0 by [0x101cc2b0]: bit 1 the mean, bit 2 the nearest, else the farthest */
static float W18P_Depth(void)
{
    ProjVertex *const *list = g_projList;   /* the projected vertices */
    uint32_t n = g_projCount;
    float depth;

    if ((g_objectDepthMode & 2) != 0) {
        float sum = 0.0f;

        while (n-- != 0) {
            sum = (float)((double)sum + (*list)->cam[2].f32);
            list++;
        }
        depth = (float)((double)sum / (double)((int32_t)g_projCount));
    } else if ((g_objectDepthMode & 4) != 0) {
        depth = Float_OfBits(0x7f7fc99eu);
        while (n-- != 0) {
            if (!((*list)->cam[2].f32 >= depth))
                depth = (*list)->cam[2].f32;
            list++;
        }
    } else {
        depth = 0.0f;
        while (n-- != 0) {
            if ((*list)->cam[2].f32 > depth)
                depth = (*list)->cam[2].f32;
            list++;
        }
    }
    if ((g_objectDepthMode & 1) != 0)
        depth = (float)((double)depth + (double)g_render268435456);
    return depth;
}

// FUNCTION: HGSIM 0x100a65e7
void __cdecl Render_DrawPolygon(const ModelPoly *poly, SceneVertex *verts)
{
    const ModelPoly *pg = poly;
    const uint8_t *idx;
    SceneVertex *v, *first, *prev, *cur;
    uint32_t n, k, type, depthBits;
    const TexCoord *table, *edge, *firstEdge;
    DrawRecord *rec;
    uint8_t andBits = 3, firstIn, prevIn, curIn;
    float depth;

    g_polyDraw.projRejected += 1;
    if (pg->count >= 3) {
        if (g_insetOn != 0) {
            if (!((double)pg->worldNormal[1].f32 >= (double)g_renderZeroF))
                return;
        } else {
            float dx, dy, dz, dot;

            v = W18P_VERT(verts, POLY_CORNERS(pg));
            dx = (float)((double)v->world[0].f32 - g_viewProj.pos[1]);
            dy = (float)((double)v->world[1].f32 - g_viewProj.pos[0]);
            dz = (float)((double)v->world[2].f32 - g_viewProj.pos[2]);
            dot = (float)(((double)pg->worldNormal[0].f32 * dx + (double)pg->worldNormal[1].f32 * dy) + (double)pg->worldNormal[2].f32 * dz);
            if ((Bits_OfFloat(dot) & 0x80000000u) == 0)
                return;
        }
    }
    g_polyDraw.projCount += 1;
    idx = POLY_CORNERS(pg);
    for (n = pg->count; n-- != 0; idx++) {
        v = W18P_VERT(verts, idx);
        if ((v->clip & 4) == 0)
            W18P_Transform(v);
        andBits &= v->clip;
    }
    if ((int8_t)andBits == 1 || (int8_t)andBits == 2)
        return;
    g_polyDraw.projClipOr = 0;
    g_polyDraw.projClipAnd = 0xf;
    g_projCount = 0;
    g_polyPlainEdges = 1;
    type = pg->kind & 0xf000u;
    table = 0;
    if (type == 0xb000 || type == 0xc000 || type == 0xd000 || type == 0xe000) {
        uint32_t t = (type >> 12) - 0xb;

        g_polyPlainEdges = 0;
        if (pg->count == 3)
            table = (pg->flags & 1) != 0 ? g_polyTexCoordsA[t] : g_polyTexCoordsB[t];
        else if (pg->count == 4)
            table = g_polyTexCoordsC[t];
    }
    idx = POLY_CORNERS(pg);
    n = pg->count;
    first = prev = W18P_VERT(verts, idx);
    firstIn = prevIn = first->clip & 1;
    if (table != 0) {
        edge = firstEdge = table;
        if (prevIn == 0)
            W18P_Out(Render_TakeVertex(first, (const uint32_t *)(const void *)firstEdge));
        for (k = 0; --n != 0;) {
            const TexCoord *e;

            idx++;
            k++;
            cur = W18P_VERT(verts, idx);
            e = &table[k];
            curIn = cur->clip & 1;
            if (curIn != prevIn)
                W18P_Out(Render_ClipEdgeNear(prev, (const uint32_t *)(const void *)edge, cur, (const uint32_t *)(const void *)e));
            prev = cur;
            edge = e;
            prevIn = curIn;
            if (curIn == 0)
                W18P_Out(Render_TakeVertex(prev, (const uint32_t *)(const void *)edge));
        }
        if (firstIn != prevIn)
            W18P_Out(Render_ClipEdgeNear(prev, (const uint32_t *)(const void *)edge, first,
                                         (const uint32_t *)(const void *)firstEdge));
    } else {
        if (prevIn == 0)
            W18P_Out(Render_TakeVertexFor(first));
        while (--n != 0) {
            idx++;
            cur = W18P_VERT(verts, idx);
            curIn = cur->clip & 1;
            if (curIn != prevIn)
                W18P_Out(Render_ClipEdgeNearCall(prev, cur));
            prev = cur;
            prevIn = curIn;
            if (curIn == 0)
                W18P_Out(Render_TakeVertexFor(prev));
        }
        if (firstIn != prevIn)
            W18P_Out(Render_ClipEdgeNearCall(prev, first));
    }
    if ((((int32_t)g_projCount) < 3 && pg->count > 2) || g_polyDraw.projClipAnd != 0)
        return;
    rec = Scene_SortAlloc();
    rec->poly = poly;
    rec->object = g_drawObjectWord;
    g_polyDraw.sortVertexNext = (ProjVertex **)g_sortNext;     /* the arena's next bytes: rec->verts */
    rec->count.u16 = (uint16_t)g_projCount;
    depth = W18P_Depth();
    depthBits = Bits_OfFloat(depth);
    rec->depth.u32 = depthBits;
    Mem_Move(g_polyDraw.sortVertexNext, g_projList, g_projCount * (uint32_t)sizeof(g_projList[0]));
    g_polyDraw.sortVertexNext = g_polyDraw.sortVertexNext + g_projCount;
    g_sortNext = (uint8_t *)g_polyDraw.sortVertexNext;                  /* the arena's next bytes */
    rec->flags = (uint16_t)Render_PolyEmit(poly, verts, pg->kind, depthBits);
    if (((int32_t)g_polyDraw.count) < ((int32_t)g_sortCapacity)) {
        uint32_t count = pg->count;

        g_polyDraw.drawnTotal += 1;
        if (((int32_t)g_projCount) > 1)
            g_polyDraw.drawn += 1;
        g_polyDraw.sortEntry[g_polyDraw.count].record = rec;
        g_polyDraw.sortEntry[g_polyDraw.count].depth.u32 = depthBits;
        g_polyDraw.count += 1;
        g_triangleCount = g_triangleCount + count - 2u;
    } else {
        g_projOk = 0;
    }
}
