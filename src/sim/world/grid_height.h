#ifndef HG_SIM_WORLD_GRID_HEIGHT_H
#define HG_SIM_WORLD_GRID_HEIGHT_H
#include <stdint.h>
#include "../data/quadnode.h"
#include "../ai/entry_collect.h"
#include "../util/access.h"

/*
 * Collision tree query at (x, y, z). A node has the bounds x min/max at +0/+4, y min/max at +8/+0xc, z min/max at
 * +0x10/+0x14, a polygon count at +0x18 and either four children at +0x1c..+0x28 (count 0) or the polygon
 * pointers from +0x2c. Returns 0 outside the node's x/z bounds (or for NULL), 2 above it or when nothing is hit,
 * 3 below it or when a polygon (with a positive float at +0x1c) that contains (x, z) is found (Poly_ContainsXZ)
 * and Poly_HeightAt reports a hit.
 */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
int __cdecl Grid_HeightAt(const QuadNode *node, const struct MeshBlock *mesh, float x, float y, float z);

/*
 * Like Grid_HeightAt without the y tests: returns 0 outside the x/z bounds, else 1, after Poly_HeightAt wrote the
 * height of the first polygon that contains (x, z) to *out (or 0 when there is none).
 */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
int __cdecl Grid_FloorAtXZ(const QuadNode *node, const struct MeshBlock *mesh, float x, float y, float z, float *out);

/*
 * Casts a segment from the centre of obj (+0x20) mirrored at vec to vec, both at the centre's height, against the
 * box at obj+0x2c (0x10034111); on a hit moves the end back by `back` along it and stores its x, ground height
 * (Cell_TestPoint) and z in out. Returns 1 on a hit, else 0.
 */
int __cdecl Obj_PushOut(const void *obj, const uint32_t *vec, float back, uint32_t *out);

#endif
