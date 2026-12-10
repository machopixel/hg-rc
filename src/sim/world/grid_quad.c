#include "../data/segment.h"
#include "grid_quad.h"
#include "../data/grid.h"
#include "../data/mesh.h"
#include "../data/quadnode.h"
#include <string.h>
#include "poly_bounds2.h"
#include "part_list.h"
#include "../misc/fns.h"
#include "collide_segment.h"
#include "gear_copy.h"
#include "../util/access.h"
#include "../ai/segment_compute.h"
#include "../fx/fx_step_2.h"
#include "../hud/render_submit.h"
#include "../fx/palette_load.h"
#include "str_compare.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../files/crt_f.h"
#include "../net/net_send.h"
#include "../crt/hg_winheap.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw_2.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/consts9.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/view9.h"
#include "../util/segment_compute.h"
#include "../util/segment_copy.h"
#include "../util/segment_slab.h"
static const float g_shotKTwoC = 2.0f;  /* (was 0x101112f0) */
static const float g_shotKOne = 1.0f;  /* (was 0x101112f4) */
static const float g_shotK2Point14748E09 = 2.14748365e+09f;  /* (was 0x101112f8) */

typedef union {
    float f;
    uint32_t u;
} W10_3Word;

// FUNCTION: HGSIM 0x10034111
int __cdecl Box_SegmentClip(const void *unused, Segment *seg, const float *box)
{
    W10_3Word nearT, farT, n, f;
    float len;

    (void)unused;
    if (box == 0)
        return 0;
    if (Segment_SlabClip(seg->startX, seg->dirX.f32, box[0], box[1], &nearT.u, &farT.u) != 0)
        return 0;
    if (Segment_SlabClip(seg->startY, seg->dirY.f32, box[2], box[3], &n.u, &f.u) != 0)
        return 0;
    /* fcomp: an unordered compare takes the "below or equal" side */
    if (n.f > nearT.f)
        nearT.u = n.u;
    if (!(f.f >= farT.f))
        farT.u = f.u;
    if (Segment_SlabClip(seg->startZ, seg->dirZ.f32, box[4], box[5], &n.u, &f.u) != 0)
        return 0;
    if (n.f > nearT.f)
        nearT.u = n.u;
    if (!(f.f >= farT.f))
        farT.u = f.u;
    if (nearT.f > farT.f)
        return 0;
    len = Segment_Length(seg);
    if (farT.f > len)
        farT.f = len;
    if (nearT.f > farT.f)
        return 0;
    Segment_PointAt(seg, nearT.f);
    return 1;
}

typedef int(__cdecl *W10_3FilterFn)(void *obj);
typedef void(__cdecl *W10_3BoxFn)(void *target, int32_t x, int32_t y, int32_t r, int32_t w, uint32_t colour);
typedef void *(__cdecl *W10_3LoadFn)(void *name, void *key, uint32_t zero);
typedef void(__cdecl *W10_3TextFn)(void *target, int32_t x, int32_t y, void *font, const char *text, void *colours);


static uint32_t W10_3Bits(float f)
{
    W10_3Word w;

    w.f = f;
    return w.u;
}

// FUNCTION: HGSIM 0x10031447
void *__cdecl Grid_QuadCell(void *box, uint32_t q, const MeshBlock *mesh)
{
    const float *b = (const float *)box;
    float x0, x1, z0, z1;
    W10_3Word yMin, yMax, fMin, fMax;
    ModelPoly *faces[100];   /* the original's 100 pointers at ebp-0x198 */
    int32_t count = 0, i, k;
    QuadNode *node, *child;

    /* x87 at 53-bit precision: each step rounds to double, the fstp to float */
    if (q & 1) {
        x0 = (float)(((double)b[1] + (double)b[0]) / (double)g_shotKTwoC +
                     (double)g_shotKOne);
        x1 = b[1];
    } else {
        x0 = b[0];
        x1 = (float)(((double)b[1] + (double)b[0]) / (double)g_shotKTwoC);
    }
    if (q & 2) {
        z0 = (float)(((double)b[5] + (double)b[4]) / (double)g_shotKTwoC +
                     (double)g_shotKOne);
        z1 = b[5];
    } else {
        z0 = b[4];
        z1 = (float)(((double)b[5] + (double)b[4]) / (double)g_shotKTwoC);
    }
    if (x0 >= x1 || z0 >= z1)
        return 0;
    yMin.u = 0x7f7fc99eu;
    yMax.u = 0xff7fc99eu;
    for (i = 0; i < mesh->polyCount.s16; i++) {
        ModelPoly *face = MESH_POLYS(mesh) + i;

        if (Poly_Bounds2D(face, mesh, x0, x1, z0, z1, &fMin.u, &fMax.u) == 0)
            continue;
        count++;
        if (count > 100) {
            yMin.u = 0x7f7fc99eu;
            yMax.u = 0xff7fc99eu;
            node = (QuadNode *)Grid_NewNode(W10_3Bits(x0), W10_3Bits(x1), yMin.u, yMax.u, W10_3Bits(z0),
                                           W10_3Bits(z1), 0);
            if (node == 0)
                return 0;
            for (k = 0; k < 4; k++) {
                node->children[k] = Grid_QuadCell(node, (uint32_t)k, mesh);
                child = node->children[k];
                if (child == 0)
                    continue;
                if (child->bounds[3].f32 > yMax.f)
                    yMax.u = child->bounds[3].u32;
                if (!(child->bounds[2].f32 >= yMin.f))
                    yMin.u = child->bounds[2].u32;
            }
            node->bounds[3].u32 = yMax.u;
            node->bounds[2].u32 = yMin.u;
            /* fcomp: equal or unordered */
            if (!(node->bounds[2].f32 < g_shotK2Point14748E09 ||
                  node->bounds[2].f32 > g_shotK2Point14748E09)) {
                node->bounds[3].u32 = 0;
                node->bounds[2].u32 = 0;
            }
            return node;
        }
        if (fMax.f > yMax.f)
            yMax.u = fMax.u;
        if (!(fMin.f >= yMin.f))
            yMin.u = fMin.u;
        faces[count - 1] = face;
    }
    if (count == 0) {
        yMax.u = 0;
        yMin.u = 0;
    }
    node = (QuadNode *)Grid_NewNode(W10_3Bits(x0), W10_3Bits(x1), yMin.u, yMax.u, W10_3Bits(z0), W10_3Bits(z1),
                                   count);
    if (node == 0)
        return 0;
    if (count > 0)
        memcpy(QUAD_ITEMS(node), faces, (uint32_t)count * sizeof(void *));
    return node;
}

/* The original's reject test of a box against the segment's bounds (fcomp: NaN rejects on the "not below" side). */
static int W10_3Outside(const float *b, float minx, float maxx, float miny, float maxy, float minz, float maxz)
{
    return minx > b[1] || !(maxx >= b[0]) || miny > b[3] || !(maxy >= b[2]) || minz > b[5] || !(maxz >= b[4]);
}

static int32_t W10_3Cell(float v, float origin)
{
    /* x87 at 53-bit precision: ((v - origin) + 28000) / 8000, truncated */
    return Render_Ftol((((double)v - (double)origin) + (double)g_shotK28000) /
                       (double)g_shotK8000);
}

// FUNCTION: HGSIM 0x10030c87
int __cdecl Grid_SegmentTest(const ModelGrid *grid, MeshBlock *points, Segment *seg)
{
    Segment tmp, best;                     /* the original's two segments at ebp-0x40 and ebp-0x7c */
    W10_3Word bestLen, len;
    float minx, maxx, miny, maxy, minz, maxz;
    int32_t i0, i1, k0, k1, i, k;
    ModelGridItem *node;
    ModelPoly *face;

    bestLen.u = 0x7f7fc99eu;
    if (grid == 0 || points == 0 || seg == 0)
        return 0;
    minx = maxx = seg->startX;
    miny = maxy = seg->startY;
    minz = maxz = seg->startZ;
    if (!(seg->endX.f32 >= minx))
        minx = seg->endX.f32;
    if (seg->endX.f32 > maxx)
        maxx = seg->endX.f32;
    if (!(seg->endZ.f32 >= minz))
        minz = seg->endZ.f32;
    if (seg->endZ.f32 > maxz)
        maxz = seg->endZ.f32;
    if (!(seg->endY.f32 >= miny))
        miny = seg->endY.f32;
    if (seg->endY.f32 > maxy)
        maxy = seg->endY.f32;
    if (W10_3Outside(&grid->bounds[0].f32, minx, maxx, miny, maxy, minz, maxz))
        return 0;
    i0 = W10_3Cell(minx, grid->centre[0].f32);
    i1 = W10_3Cell(maxx, grid->centre[0].f32);
    k0 = W10_3Cell(minz, grid->centre[2].f32);
    k1 = W10_3Cell(maxz, grid->centre[2].f32);
    if (i0 > 7 || i1 < 0 || k0 > 7 || k1 < 0)
        return 0;
    for (i = i0; i <= i1; i++) {
        if (i < 0 || i >= 7)
            continue;
        for (k = k0; k <= k1; k++) {
            const ModelGridCell *cell;

            if (k < 0 || k >= 7)
                continue;
            cell = &grid->cells[i][k];
            if (W10_3Outside(&cell->bounds[0].f32, minx, maxx, miny, maxy, minz, maxz) || cell->items == 0 ||
                cell->count == 0)
                continue;
            for (node = cell->items; node != 0; node = node->next) {
                face = node->value;
                Segment_Copy(&tmp, seg);
                if (face == 0 || Collide_SegmentFace(face, MESH_VERTS(points), &tmp) == 0)
                    continue;
                len.f = Segment_Length(&tmp);
                if (!(len.f >= bestLen.f)) {
                    bestLen.u = len.u;
                    Segment_Copy(&best, &tmp);
                }
            }
        }
    }
    if (bestLen.f >= g_shotKHuge)
        return 0;
    Segment_Copy(seg, &best);
    return 1;
}
