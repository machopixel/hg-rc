#ifndef HG_SIM_WORLD_POLY_CONTAINS_2_H
#define HG_SIM_WORLD_POLY_CONTAINS_2_H
#include <stdint.h>
#include "../weapon/blast_damage.h"

/* Whether the point (x, y) lies inside the polygon poly (vertex count = word +2, at least 3; byte indexes into
 * the 0x58-byte vertices at poly + dword +4; a vertex's x, y are the floats +0x10, +0x14): 0 unless the vertices
 * surround the point on all four sides, then the edges are walked (from the last index down) counting crossings to
 * the left and right, as the original does with its two flags; returns 0 or 1. */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
int __cdecl Poly_ContainsPoint(const struct ModelPoly *poly, const struct SceneVertex *verts, float x, float y);

#endif
