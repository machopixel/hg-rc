#include "collide_segment.h"
#include "../data/segment.h"
#include "../data/mesh.h"
#include "../data/quadnode.h"
#include "../data/modelobject.h"
#include "collide_nearest.h"
#include "../weapon/obj_box.h"
#include "../fx/vec_length.h"
#include "gear_copy.h"
#include "../ai/segment_compute.h"
#include "../ai/segment_advance.h"
#include "bits_of.h"
#include "cache_dump.h"
#include "../fx/fx_step_2.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/collide.h"
#include "../data/consts9.h"
#include "../misc/misc_kinds.h"
#include "../util/segment_advance.h"
#include "../util/segment_compute.h"
#include "../util/segment_copy.h"
#include "../util/segment_slab.h"
#include "obj_box.h"
#include "world_cells.h"
static const float g_shotKFourC = 4.0f;  /* (was 0x101112d0) */

// FUNCTION: HGSIM 0x1002cf23
int __cdecl Obj_ClipSegment(MdlPtr obj, Segment *seg)
{
    QuadNode *box;
    uint32_t near_, far_, n2, f2;
    int axis;
    float length;

    Obj_EnsureBox(obj);
    box = obj->box;
    if (box == 0)
        return 0;
    if (Segment_SlabClip(Float_OfBits(*(u32a *)&seg->startX), Float_OfBits(seg->dirX.u32), box->bounds[0].f32, box->bounds[1].f32, &near_, &far_) != 0)
        return 0;
    axis = 0;
    if (Segment_SlabClip(Float_OfBits(*(u32a *)&seg->startY), Float_OfBits(seg->dirY.u32), box->bounds[2].f32, box->bounds[3].f32, &n2, &f2) != 0)
        return 0;
    if (Float_OfBits(n2) > Float_OfBits(near_)) {
        axis = 1;
        near_ = n2;
    }
    if (!(Float_OfBits(f2) >= Float_OfBits(far_)))
        far_ = f2;
    if (Segment_SlabClip(Float_OfBits(*(u32a *)&seg->startZ), Float_OfBits(seg->dirZ.u32), box->bounds[4].f32, box->bounds[5].f32, &n2, &f2) != 0)
        return 0;
    if (Float_OfBits(n2) > Float_OfBits(near_)) {
        near_ = n2;
        axis = 2;
    }
    if (!(Float_OfBits(f2) >= Float_OfBits(far_)))
        far_ = f2;
    if (Float_OfBits(near_) > Float_OfBits(far_))
        return 0;
    if (near_ & 0x80000000u) {
        g_collide.entryDistance = near_;
        near_ = 0;
    }
    length = Segment_Length(seg);
    if (Float_OfBits(far_) > length)
        far_ = Bits_OfFloat(length);
    if (Float_OfBits(near_) > Float_OfBits(far_))
        return 0;
    Segment_PointAt(seg, Float_OfBits(near_));
    switch (axis) {
    case 0:
        g_collide.normal[2].u = 0;
        g_collide.normal[1].u = g_collide.normal[2].u;
        g_collide.normal[0].u = seg->deltaX > g_shotKZeroC ? 0xbf800000u : 0x3f800000u;     /* -1.0 / 1.0 */
        break;
    case 1:
        g_collide.normal[2].u = 0;
        g_collide.normal[0].u = g_collide.normal[2].u;
        g_collide.normal[1].u = seg->deltaY > g_shotKZeroC ? 0xbf800000u : 0x3f800000u;
        break;
    case 2:
        g_collide.normal[1].u = 0;
        g_collide.normal[0].u = g_collide.normal[1].u;
        g_collide.normal[2].u = seg->deltaZ > g_shotKZeroC ? 0xbf800000u : 0x3f800000u;
        break;
    }
    return 1;
}

// FUNCTION: HGSIM 0x1002e790
int __cdecl Collide_SegmentFace(const ModelPoly *face, const SceneVertex *points, Segment *seg)
{
    const ModelPoly *poly = face;
    uint32_t nx = poly->worldNormal[0].u32, ny = poly->worldNormal[1].u32, nz = poly->worldNormal[2].u32;
    float den, d, num, t;
    double numd, td;
    const SceneVertex *p;
    uint32_t px, py, pz;

    den = (float)((double)Float_OfBits(nx) * seg->dirX.f32 + (double)Float_OfBits(ny) * seg->dirY.f32
                  + (double)Float_OfBits(nz) * seg->dirZ.f32);
    if ((Bits_OfFloat(den) & 0x80000000u) == 0)
        return 0;
    p = &points[POLY_CORNERS(poly)[0]];
    d = (float)-((double)Float_OfBits(nx) * p->world[0].f32 + (double)Float_OfBits(ny) * p->world[1].f32
                 + (double)Float_OfBits(nz) * p->world[2].f32);
    numd = (double)Float_OfBits(nx) * seg->startX + (double)Float_OfBits(ny) * seg->startY
           + (double)Float_OfBits(nz) * seg->startZ + d;
    num = (float)numd;
    if (!(numd >= g_shotKTinyB))
        return 0;
    td = -(double)num / den;
    t = (float)td;
    if (!(td >= g_shotKTinyB) || t > seg->length.f32)
        return 0;
    px = Bits_OfFloat((float)((double)seg->dirX.f32 * t + seg->startX));
    py = Bits_OfFloat((float)((double)seg->dirY.f32 * t + seg->startY));
    pz = Bits_OfFloat((float)((double)seg->dirZ.f32 * t + seg->startZ));
    if (Collide_FacePlane(face, points, px, py, pz) == 0)
        return 0;
    Segment_SetEnd(seg, Float_OfBits(px), Float_OfBits(py), Float_OfBits(pz));
    g_collide.normal[0].u = nx;
    g_collide.normal[1].u = ny;
    g_collide.normal[2].u = nz;
    return 1;
}

// FUNCTION: HGSIM 0x1002d5e0
int __cdecl Collide_SegmentModel(MdlPtr obj, void *seg)
{
    MeshBlock *model = (obj->block);
    int i;

    if (model == 0)
        return 0;
    for (i = 0; i < model->polyCount.s16; i++) {
        if (Collide_SegmentFace(MESH_POLYS(model) + i, MESH_VERTS(model), seg) != 0)
            return 1;
    }
    return 0;
}

/* The search of Collide_SegmentCells (skip_kind6 0) and Collide_SegmentCellsSolid (skip_kind6 1). */
static int W7l_NearestHit(Segment *seg, MdlPtr *out, int id, int skip_kind6)
{
    MdlPtr hit_node = 0;
    uint32_t best = 0x7f7fc99eu;      /* 3.4e38 */
    Segment copy, cut, hit;
    uint32_t dist, a, b, c;
    MdlPtr list;
    int k = 0;

    if (!(Segment_Length(seg) > g_shotKZeroD))
        return Collide_NearestSegment(seg->startX, seg->startY, seg->startZ, (void **)out);
    if (g_world.currentCell == 0)
        return 0;
    World_CellsNear(seg->startX, seg->startZ);
    while ((list = CELL_MODEL(g_visibleCells[k])) != 0) {
        MdlPtr node;

        k++;
        for (node = list->listPrev; node != 0; node = node->listPrev) {
            MdlPtr found;

            if (skip_kind6) {
                if ((node->flags2 & 0x100) != 0 || node->at034.u32 == 6)
                    continue;
            } else if ((node->flags2 & 0x100) != 0 && ((uint32_t)node->level == (uint32_t)id || id < 0)) {
                continue;
            }
            dist = best;
            Segment_Copy(&copy, seg);
            found = Collide_SegmentNode(node, &copy, &cut, &dist, &a, &b, &c);
            if (found != 0 && !(Float_OfBits(dist) >= Float_OfBits(best))) {
                best = dist;
                Segment_Copy(&hit, &cut);
                hit_node = found;
                g_collide.push[0].u = a;
                g_collide.push[1].u = b;
                g_collide.push[2].u = c;
            }
        }
    }
    *out = hit_node;
    if (hit_node == 0)
        return 0;
    Segment_Copy(seg, &hit);
    return 1;
}

// FUNCTION: HGSIM 0x1002dda9
int __cdecl Collide_SegmentCells(Segment *seg, MdlPtr *out, int id)
{
    return W7l_NearestHit(seg, out, id, 0);
}

// FUNCTION: HGSIM 0x1002e362
int __cdecl Collide_SegmentCellsSolid(Segment *seg, MdlPtr *out)
{
    return W7l_NearestHit(seg, out, 0, 1);
}

// FUNCTION: HGSIM 0x1002e569
int __cdecl Collide_SegmentObject(MdlPtr obj, Segment *seg, float t)
{
    uint32_t kind;

    if (!(Segment_Length(seg) > g_shotKZeroD))
        return 1;
    kind = obj->at034.u32;
    if (W7l_HasSegmentTest(kind))           /* the kind's tests by name (misc/misc_kinds.c; the original's table 0x10138bc0) */
        return W7l_SegmentTest(kind, obj, seg);
    if (W7l_HasPointTest(kind)) {
        float x = seg->startX, y = seg->startY, z = seg->startZ;
        float sx = (float)(((double)seg->endX.f32 - x) / g_shotKFourC);
        float sy = (float)(((double)seg->endY.f32 - y) / g_shotKFourC);
        float sz = (float)(((double)seg->endZ.f32 - z) / g_shotKFourC);
        int i;

        for (i = 0; i < 4; i++) {
            x = (float)((double)x + sx);
            y = (float)((double)y + sy);
            z = (float)((double)z + sz);
            if (W7l_PointTest(kind, obj, x, y, z) != 0) {
                Segment_SetEnd(seg, x, y, z);
                g_collide.normal[2].u = 0;
                g_collide.normal[1].u = g_collide.normal[2].u;
                g_collide.normal[0].u = g_collide.normal[1].u;
                return 1;
            }
        }
        return 0;
    }
    Collide_SetNormal(obj, seg, t);
    return 1;
}
