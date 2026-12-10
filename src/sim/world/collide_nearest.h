/*
 * Functions around 0x10025dc3..0x1002e6de: the 0x30-byte records at g_debris that Debris_RandomVelocity randomises,
 * and the segment/cell queries built on the object list that World_CellsNear fills (g_visibleCells). Segment: see
 * ai/segment_compute.h.
 */
#ifndef HG_SIM_UNSORTED_1002_W3O_H
#define HG_SIM_UNSORTED_1002_W3O_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Tests the point (x, y, z) against the three kinds of cell objects (type dword at +0x34: 5, 8, 0) that
 * hang (next at +0x18) off each entry of the list World_CellsNear(x, z) builds, through the original tests at
 * 0x100035df, 0x10001e1f and 0x10002775 (node, x, y, z, &result). Remembers the node of the last hit in
 * [0x109e8230] and the 3 dwords at g_collide.normal of the best hit in g_collide.best. Returns the best result
 * (float, in st(0)): see the code for the 3.4e38 limits and the floats at 0x101112c4/c8/cc.
 */
double __cdecl Cell_TestPoint(float x, float y, float z);

/* Finds the segment-list entry nearest to (x, y, z) with Collide_NearestNode into *found, then runs Collide_KindTest on it; 1 if both succeed. */
int __cdecl Collide_NearestSegment(float x, float y, float z, void **found);

struct ModelObject;
/* Walks the list at first+0x10 (next at +0x10) and returns the node with the smallest Obj_SphereDistance(node, x, y, z) below 3.4e38, or NULL. */
void *__cdecl Collide_NearestNode(struct ModelObject *first, float x, float y, float z);

/* Calls the function stored at table 0x10138bc0 + 12 * [obj+0x34] with (obj, x, y, z) and returns its result, or 1 if there is none. */
int __cdecl Collide_KindTest(struct ModelObject *obj, float x, float y, float z);

/* dir = vec[0..2] - obj+0x44.. (or vec[3..5] - obj+0x44.. unless t is 10.0) into g_collide.normal.., normalised with Vec_NormaliseTable; first Segment_PointAt(vec, t) when t > the float at 0x101112c4. */
struct Segment;
void __cdecl Collide_SetNormal(struct ModelObject *obj, struct Segment *vec, float t);

#endif
