/*
 * Functions in 0x100278c0..0x1002e91e (debug log, resource cache, debris pieces, collision walk). Floating point
 * follows the original x87 code with the game's control word (53-bit precision): every intermediate is a double and
 * only a store to a float rounds to float (see world/bits_of.h for the FCOM idioms). Floats the original only moves
 * are raw bits.
 */
#ifndef HG_SIM_UNSORTED_1002_W8U_H
#define HG_SIM_UNSORTED_1002_W8U_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

/* The C library of the DLL: sprintf 0x100fc780, fclose 0x100fd760, fabs 0x100fcb70 (double in, st(0) out). */
#define W8U_FABS_1002 hg_fabs

/* For an object with bit 0 of +0x94: rebuilds its matrix +0xc (and +0x4c) around its pivot object +0x8c and
 * recurses into the children (+4, next +8). */
void __cdecl Obj_RebuildPivot(NodePtr obj);

/*
 * (node, segment, out segment, distance (in/out), out a, b, c): nearest hit of the segment against the node's
 * sphere test and its children (recursively); returns the hit node or 0.
 */
struct Segment;
MdlPtr __cdecl Collide_SegmentNode(MdlPtr node, const struct Segment *seg, struct Segment *outSeg, uint32_t *dist, uint32_t *outA,
                              uint32_t *outB, uint32_t *outC);

/* (face, points, x, y, z as float bits): picks the projection plane by the largest normal component. */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
int __cdecl Collide_FacePlane(const struct ModelPoly *face, const struct SceneVertex *points, uint32_t x, uint32_t y, uint32_t z);

#endif
