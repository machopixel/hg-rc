/*
 * Functions in 0x100200d1..0x1002ff6e. Floating point follows the original x87 code with the game's control word
 * (53-bit precision): every intermediate is a double, and only a store to a float rounds to float (see
 * world/bits_of.h for the FCOM idioms). Floats that the original only moves as dwords are passed as raw bits
 * (uint32_t). Segment: the 0x38-byte ray records of ai/segment_compute.h (start +0, end +0xc, vector +0x18, unit
 * vector +0x24, length +0x30).
 */
#ifndef HG_SIM_UNSORTED_1002_W7L_H
#define HG_SIM_UNSORTED_1002_W7L_H

#include "../util/access.h"
#include <stdint.h>
#include "../routines.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

/*
 * Releases an object: unless its +0x90 text contains "WRF" or "WBZ" (then Node_UnlinkCellsTree, Node_Update and
 * Part_UpdatePosition run), 0x10029b1f(obj) and done(obj) when given. Then Debris_Clear of Debris_Find(obj) when
 * that is not -1.
 */
void __cdecl Obj_Release(NodePtr obj, ObjectDoneRt done);
/* A shrinking object's "done" routine by name (the keyed values' +0x10): done(obj); nothing for the empty number. */
void __cdecl Object_Done(ObjectDoneRt done, void *obj);

/*
 * Per frame for the player object: plays the pending sound [g_collide.pendingSound] (+ Rand_Mod(5)) once with
 * Hud_ShakeSound and counts it in [g_collide.soundCount] (more than 4: Gear_NetDamage(obj)); with [0x1015ef0c] set it starts
 * the "AFXHDMLG" / "AFXHDMLD" effects (Sound_PlayNamedSlot) once when the word obj+0x560 gets bit 0x80 / 0x40 under the
 * conditions of the code; [g_collide.lastMode] = obj+0x4f0.
 */
void __cdecl Collide_PlayPendingSound(GearPtr obj);

struct Segment;
/*
 * Clips the segment against the box obj+0x98 (Obj_EnsureBox(obj) first) with 0x1009cfd4 on the three axes;
 * returns 0 when it misses. Otherwise moves the segment end to the entry distance (Segment_PointAt) and stores
 * the normal of the entry face (+-1.0 on the axis of entry) in g_collide.normal..48; a negative entry distance is
 * kept in [g_collide.entryDistance] and replaced by 0. Returns 1.
 */
int __cdecl Obj_ClipSegment(MdlPtr obj, struct Segment *seg);

/* 1 when the segment hits one of the faces (Collide_SegmentFace) of the model obj+0x30, else 0. */
int __cdecl Collide_SegmentModel(struct ModelObject *obj, void *seg);

/*
 * Nearest hit of the segment among the objects of the cell lists (World_CellsNear of its start, table
 * g_visibleCells, nodes chained at +0x18) through 0x1002dfbb; objects with bit 0x100 in word +2 are skipped when
 * their word +0x24 is id or id < 0. *out = the hit node; on a hit the segment is cut (Segment_Copy) and the
 * three dwords of the hit go to g_collide.push..60; returns 1, else 0. A segment not longer than f[0x101112c4]
 * uses Collide_NearestSegment instead. 0 when [g_world.currentCell] is null.
 */
int __cdecl Collide_SegmentCells(struct Segment *seg, MdlPtr *out, int id);

/* As Collide_SegmentCells without an id: skips every object with bit 0x100 in word +2 and those whose dword +0x34 is 6. */
int __cdecl Collide_SegmentCellsSolid(struct Segment *seg, MdlPtr *out);

/*
 * Collision of the segment with an object by kind (dword +0x34, table of 0xc-byte entries at 0x10138bc0): the
 * segment test of the kind (+4) when it has one, else four steps of a quarter (f[0x101112d0]) along the
 * segment with the point test (+0) moving the segment end to the first point inside (normal g_collide.normal.. =
 * 0, returns 1; 0 when none is inside), else Collide_SetNormal(obj, seg, t) and 1. 1 for a segment not longer than
 * f[0x101112c4].
 */
int __cdecl Collide_SegmentObject(struct ModelObject *obj, struct Segment *seg, float t);

/*
 * Segment against one face (normal at +0x18, first point index the byte at face + face[+4] into the 0x58-byte
 * points): when the segment runs against the normal and the hit distance is within [f[0x101112d4], seg+0x30]
 * and 0x1002e91e accepts the point, moves the segment end there (Segment_SetEnd), stores the normal at
 * g_collide.normal.. and returns 1; else 0.
 */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
int __cdecl Collide_SegmentFace(const struct ModelPoly *face, const struct SceneVertex *points, struct Segment *seg);

/* 0 for a null object or without +0x98; else by kind +0x34: 0 -> 0x78, 5 -> 0x1003218b(+0x98), others 0. */
uint32_t __cdecl Obj_GridSize(MdlPtr obj);

#endif
