#ifndef HG_SIM_WORLD_BOX_SEGMENT_H
#define HG_SIM_WORLD_BOX_SEGMENT_H
#include <stdint.h>
#include "../data/quadnode.h"
#include "../misc/plugin_load.h"
#include <stdarg.h>

/*
 * (box, data, segment): the segment's slab overlaps on the three axes (Segment_SlabClip against box +0/+4, +8/+0xc,
 * +0x10/+0x14), clipped to [0, length]; when they meet, the faces: Obj_ClosestHit(box, data, segment) when the
 * face count +0x18 is 0, else Collide_SegmentFace(face, data + 0x18, segment) for each face pointer at +0x2c.
 * 1 on a hit, else 0.
 */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
struct Segment;
int __cdecl Box_SegmentTest(QuadNode *box, struct MeshBlock *data, struct Segment *seg);

#endif
