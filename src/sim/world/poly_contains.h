/*
 * Functions of HGSIM.DLL around 0x1002b000..0x1002f000: point tests against a mesh of polygons, and two functions
 * that set up object widgets and call their methods.
 *
 * Mesh layout, as far as these functions use it (mesh = the dword at +0x30 of
 * an object):
 *   +6 (short)   number of polygon records
 *   +8 (dword)   offset from the mesh to the polygon records, 0x28 bytes each
 *   +0x18        vertex array, 0x58 bytes per vertex, x/y/z floats at +0xc/+0x10/+0x14
 * Polygon record: word +2 = number of vertices, dword +4 = offset from the
 * record to a byte list of vertex numbers, floats +0x18/+0x1c/+0x20 = plane
 * normal (used by Poly_HeightAt; +0x1c is also compared with the float at 0x101112c0).
 * Floating point is done as the original's x87 did it (see util/util_defs.h).
 */
#ifndef HG_SIM_UNSORTED_1002_W3Q_H
#define HG_SIM_UNSORTED_1002_W3Q_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Plane of a polygon at (x, z): out = y of the plane through the polygon's first
 * vertex, (vy - ((n.x * (x - vx) + n.z * (z - vz)) + K) / n.y) with K the float at
 * 0x101112c4. Copies the three plane floats to g_collide.normal, g_collide.normal[1], g_collide.normal[2].
 * Returns 1 when y is below the result (or unordered with it), else 0.
 */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
int __cdecl Poly_HeightAt(const struct ModelPoly *poly, const struct SceneVertex *verts, float x, float y, float z, float *out);
/*
 * Point (a, b) inside the polygon, in the plane of the vertex x (+0xc) and z (+0x14)
 * for Poly_ContainsXZ, of x and y (+0x10) for Poly_ContainsXY: counts how the polygon's edges
 * cross the horizontal line through b to the left and right of a. Returns 1 inside or on
 * an edge, else 0. Polygons with fewer than 3 vertices, or with every vertex on one side
 * of a or b, give 0.
 */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
int __cdecl Poly_ContainsXZ(const struct ModelPoly *poly, const struct SceneVertex *verts, float a, float b);
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
int __cdecl Poly_ContainsXY(const struct ModelPoly *poly, const struct SceneVertex *verts, float a, float b);
/*
 * Looks through the polygons of obj's mesh (obj+0x30) for the first one with +0x1c above
 * the float at 0x101112c0 that contains (a, c) (Poly_ContainsXZ); then
 * returns Poly_HeightAt's answer for it with y = b. 0 when there is none.
 */
int __cdecl Mesh_FindFloor(const struct ModelObject *obj, float a, float b, float c);
/*
 * The same search over the polygons with +0x1c below the float at 0x101112c0; the answer is 1 when
 * b is above the height of the polygon's plane at (a, c) (height computed with the
 * float at 0x101112c0 as K). Copies the plane floats to g_collide.normal..48. 0 when none.
 */
int __cdecl Mesh_AboveCeiling(const struct ModelObject *obj, float a, float b, float c);
/*
 * When the dword obj+0x98 is set: Grid_PointRelation(obj[0x98], obj[0x2c], a, b, c) & 1,
 * otherwise Mesh_FindFloor(obj, a, b, c).
 */
int __cdecl Obj_PointBelowFloor(MdlPtr obj, float a, float b, float c);
/* Grid_FloorAt(obj[0x98], obj[0x2c], a, b, c, d) with a, b, c floats and d a float pointer. */
int __cdecl Obj_FloorAt(MdlPtr obj, float a, float b, float c, float *d);

#endif
