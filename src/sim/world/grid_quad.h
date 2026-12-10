/*
 * Game functions of HGSIM.DLL around 0x10030000..0x1003ffff.
 */
#ifndef HG_SIM_UNSORTED_1003_W10_H
#define HG_SIM_UNSORTED_1003_W10_H

#include <stdint.h>

#include "../util/access.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Segment seg (ai/segment_compute.h) against the box (six floats: min/max x, y, z): slab by slab with
 * Segment_SlabClip (start and unit direction of the segment), keeping the latest entry and the earliest exit. 0 when
 * box is 0, a slab misses, the entry comes after the exit or after the segment's length (Segment_Length);
 * otherwise cuts the segment at the entry (Segment_PointAt) and returns 1. The first argument is not used. */
struct Segment;
int __cdecl Box_SegmentClip(const void *unused, struct Segment *seg, const float *box);

/* Quadtree cell q (bit 1: upper x half, bit 2: upper z half) of the box (+0/+4 x, +0x10/+0x14 z) over the faces of
 * mesh (word +6 faces of 0x28 bytes at mesh + dword +8): 0 when the cell is empty. The faces Poly_Bounds2D finds in the
 * cell are counted; up to 100 they go into a new leaf (Grid_NewNode(x, z bounds, y range, count) + their pointers at
 * +0x2c); above 100 the cell becomes a node whose four children (+0x1c..) are built recursively and whose y range is
 * theirs (cleared when the minimum is exactly [0x101112f8]). Returns the new record or 0. */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
void *__cdecl Grid_QuadCell(void *box, uint32_t q, const struct MeshBlock *mesh);

/* Segment seg (ai/segment_compute.h) against the collision grid: the grid's box (+0..+0x14) and 7 x 7 cells of 0x20
 * bytes (+0x24, rows of 0xe0, cell from (min - origin +0x18/+0x20 + 28000) / 8000) are tested against the
 * segment's bounding box; for every face of the matching cells (list +0x1c, face at node+4) a copy of the segment is
 * cut by Collide_SegmentFace(face, points+0x18, copy) and the shortest result kept. 0 when nothing is hit, otherwise seg
 * becomes the shortest cut and the result is 1. */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
struct ModelGrid;
int __cdecl Grid_SegmentTest(const struct ModelGrid *grid, struct MeshBlock *points, struct Segment *seg);

/* Switches the model of the record index (0x109b9e20 + index * 0x7e) to the level's model (+0x50 + level * 4, name at
 * +8 + level * 0x10, kind word +0x74 + level * 2). Nothing (1) while +0x7c is set; the record pointer when the level is
 * already set. A missing model is loaded (0x100ba7d5, Wtb_Read) and attached to the record's node +0x60 (made from the
 * unit's node or the record +0x48's, Node_New / Node_InitChild by mode), the name copied to node+0x90; a level of kind
 * 0x50 already present keeps it (1). Then the model is shown (kind 0x70 or not), the previous level's state taken over
 * and hidden, the unit's node refreshed for flag 0x4000 (+0x1c bit 0x800) and +4 = level; 1. 0 when a load fails. */
uintptr_t __cdecl Slot_LoadModel(int32_t index, int32_t level, NodePtr mode);

#endif
