#include "../misc/plugin_load.h"
#include "../data/segment.h"
#include "../data/quadnode.h"
#include "../data/mesh.h"
#include "mono_clear.h"
#include "collide_segment.h"
#include "../ai/segment_compute.h"
#include "../fx/fx_step_2.h"
#include "bits_of.h"
#include "../util/segment_compute.h"
#include "../util/segment_slab.h"
#include "box_segment.h"

// FUNCTION: HGSIM 0x10031ce0
int __cdecl Box_SegmentTest(QuadNode *box, MeshBlock *data, Segment *seg)
{
    uint32_t nearV, farV, n2, f2;       /* [ebp-4], [ebp-0x1c], [ebp-0xc], [ebp-0x18] */
    float len;
    ModelPoly **faces;
    int i;

    if (box == 0)
        return 0;
    if (Segment_SlabClip(seg->startX, seg->dirX.f32, box->bounds[0].f32, box->bounds[1].f32, &nearV, &farV) != 0)
        return 0;
    if (Segment_SlabClip(seg->startY, seg->dirY.f32, box->bounds[2].f32, box->bounds[3].f32, &n2, &f2) != 0)
        return 0;
    if ((double)Float_OfBits(n2) > (double)Float_OfBits(nearV))
        nearV = n2;
    if (!((double)Float_OfBits(f2) >= (double)Float_OfBits(farV)))
        farV = f2;
    if (Segment_SlabClip(seg->startZ, seg->dirZ.f32, box->bounds[4].f32, box->bounds[5].f32, &n2, &f2) != 0)
        return 0;
    if ((double)Float_OfBits(n2) > (double)Float_OfBits(nearV))
        nearV = n2;
    if (!((double)Float_OfBits(f2) >= (double)Float_OfBits(farV)))
        farV = f2;
    if ((double)Float_OfBits(nearV) > (double)Float_OfBits(farV))
        return 0;
    if ((nearV & 0x80000000u) != 0)
        nearV = 0;
    len = Segment_Length(seg);
    if ((double)Float_OfBits(farV) > (double)len)
        farV = Bits_OfFloat(len);
    if ((double)Float_OfBits(nearV) > (double)Float_OfBits(farV))
        return 0;
    if (box->count == 0)
        return Obj_ClosestHit(box, data, seg) != 0 ? 1 : 0;
    faces = QUAD_ITEMS(box);
    for (i = 0; i < box->count; i++) {
        ModelPoly *face = *faces;

        faces++;
        if (Collide_SegmentFace(face, MESH_VERTS(data), seg) != 0)
            return 1;
    }
    return 0;
}
