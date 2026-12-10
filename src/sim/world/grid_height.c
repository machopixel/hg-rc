#include "../data/segment.h"
#include "../ai/entry_collect.h"
#include "bits_of.h"
#include "../data/modelobject.h"
#include "../data/mesh.h"
#include "../data/quadnode.h"
#include "../misc/fns.h"
#include "../ai/display_restart.h"
#include "../ai/entry_nearest.h"
#include "poly_contains.h"
#include "obj_bounds.h"
#include "str_compare.h"
#include "../view/view.h"
#include "collide_nearest.h"
#include "../ai/segment_compute.h"
#include <stdint.h>
#include "../ai/segment_advance.h"
#include "../crt/crt_f.h"
#include "grid_quad.h"
#include "../data/view.h"
#include "../data/collide.h"
#include "../data/entries.h"
#include "../data/consts9.h"
#include "../data/screen9.h"
#include "../util/segment_advance.h"
#include "../util/segment_compute.h"
#include "box_set.h"
#include "grid_height.h"

// FUNCTION: HGSIM 0x10031acd
int __cdecl Grid_HeightAt(const QuadNode *node, const MeshBlock *mesh, float x, float y, float z)
{
    const SceneVertex *verts;
    int32_t i;
    int r;
    float hit;

    if (node == 0)
        return 0;
    if (!(x >= node->bounds[0].f32) || x > node->bounds[1].f32 || !(z >= node->bounds[4].f32) || z > node->bounds[5].f32)
        return 0;
    if (y > node->bounds[3].f32)
        return 2;
    if (!(y >= node->bounds[2].f32))
        return 3;
    if ((uint32_t)node->count == 0) {
        for (i = 0; i < 4; i++) {
            r = Grid_HeightAt(node->children[i], mesh, x, y, z);
            if (r != 0)
                return r;
        }
        return 2;
    }
    verts = MESH_VERTS(mesh);
    for (i = 0; i < node->count; i++) {
        const ModelPoly *poly = QUAD_ITEMS(node)[i];

        if (poly->worldNormal[1].f32 > g_shotKZeroE && Poly_ContainsXZ(poly, verts, x, z) != 0)
            return Poly_HeightAt(poly, verts, x, y, z, &hit) != 0 ? 3 : 2;
    }
    return 2;
}

// FUNCTION: HGSIM 0x10031f95
int __cdecl Grid_FloorAtXZ(const QuadNode *node, const MeshBlock *mesh, float x, float y, float z, float *out)
{
    const SceneVertex *verts;
    int32_t i;

    if (node == 0)
        return 0;
    if (!(x >= node->bounds[0].f32) || x > node->bounds[1].f32 || !(z >= node->bounds[4].f32) || z > node->bounds[5].f32)
        return 0;
    if ((uint32_t)node->count == 0) {
        for (i = 0; i < 4; i++) {
            if (Grid_FloorAtXZ(node->children[i], mesh, x, y, z, out) != 0)
                return 1;
        }
        *(u32a *)out = 0;
        return 1;
    }
    verts = MESH_VERTS(mesh);
    for (i = 0; i < node->count; i++) {
        const ModelPoly *poly = QUAD_ITEMS(node)[i];

        if (poly->worldNormal[1].f32 > g_shotKZeroE && Poly_ContainsXZ(poly, verts, x, z) != 0) {
            Poly_HeightAt(poly, verts, x, y, z, out);
            return 1;
        }
    }
    *(u32a *)out = 0;
    return 1;
}

// FUNCTION: HGSIM 0x1003387d
int __cdecl Obj_PushOut(const void *obj, const uint32_t *vec, float back, uint32_t *out)
{
    Segment seg;
    uint32_t cx, cy, cz;
    float dx, dz;
    uint32_t px, pz;
    const EntryRecord *e = (const EntryRecord *)obj;     /* an entry (Entry_Fill) */

    if (obj == 0 || e->object == 0 || e->object->block == 0 || vec == 0 || out == 0)
        return 0;
    cx = *(const u32a *)&e->pos[0];
    cy = *(const u32a *)&e->pos[1];
    cz = *(const u32a *)&e->pos[2];
    dx = (float)((double)W7m_Float(vec[0]) - (double)W7m_Float(cx));
    dz = (float)((double)W7m_Float(vec[2]) - (double)W7m_Float(cz));
    /* the segment from the centre mirrored at vec to vec; the original computes the mirrored y as well, but then
     * uses the centre's y for both ends (the y results are unused, so they are left out here) */
    px = W7m_Bits((float)((double)W7m_Float(cx) - (double)dx));
    pz = W7m_Bits((float)((double)W7m_Float(cz) - (double)dz));
    Box_Set(&seg, W7m_Float(px), W7m_Float(cy), W7m_Float(pz), W7m_Float(vec[0]), W7m_Float(cy),
                 W7m_Float(vec[2]));
    Segment_ComputeLength(&seg);
    if (Box_SegmentClip(e->object, &seg, &e->box[0].f32) == 0)
        return 0;
    Segment_PointAt(&seg, (float)((double)W7m_Float(seg.length.u32) - (double)back));
    out[0] = seg.endX.u32;
    out[2] = seg.endZ.u32;
    out[1] = Bits_OfFloat((float)Cell_TestPoint(W7m_Float(seg.endX.u32), W7m_Float(seg.endY.u32), W7m_Float(seg.endZ.u32)));
    return 1;
}
