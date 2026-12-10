/*
 * The within-range test 0x100687a3 and the unit collision and movement chain.
 */
#ifndef HG_SIM_UNSORTED_1006_W16_H
#define HG_SIM_UNSORTED_1006_W16_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Whether unit b's position (record +0x58 / +0x5c / +0x60) is within b's radius (+0x53c) of a's collision box (record
 * +0x284), in a's frame: the position moved by minus a's node position (Node_GetPosition, Vec_Add) and turned by
 * minus its angles (Node_WorldPoint, Vec_RotateXYZ), then Box_NearPoint with the out pointers. x / y / z are not used.
 * 0 when a or b is null.
 */
int __cdecl Unit_InsideBox(GearPtr a, GearPtr b, float x, float y, float z, float *outX, float *outY,
                         float *outZ);

/*
 * Unit-against-unit collision for the unit record `self` moving to (*x, *y, *z): against every other unit of the gear
 * table (0x109e8b40, [0x1015dc64] of them; skipped: empty, own id, no record, a kind Unit_IsVehicleKind counts unless the
 * record +0x58c is 2, record flag +0x560 & 0x100, unit flag +0x1c & 0x4000) it tests the sum of the two radii (+0x53c)
 * against the distance (Vec_Length), or for box-collision units (+0x29c == 1) Unit_BoxCollide / Unit_InsideBox /
 * Unit_BoxesOverlap. On contact *hit = the other gear, the position is pushed out of the other unit (or kept, for a box
 * unit), the push direction goes to [g_collide.push..60] and, times half the speed difference (+0x554..), to the record
 * +0x548..+0x550. A unit in state 4 (+0x4f0) is instead handed to Gear_NetDamage. The unit that is "riding" on self
 * (gear +0x84 == own id, lower index) and the plain sphere case end the search; the box cases go on. Returns 1 on
 * contact.
 */
int __cdecl Unit_CollideUnits(GearPtr self, float *x, float *y, float *z, UnitPtr *hit);

/*
 * The move of the unit record `rec` by (dx, dy, dz) from its unit's position (+0x58..): the target goes to *x / *y /
 * *z, then it is checked against the other units (Unit_CollideUnits: the unit's +0x84 = the gear's id), the ground objects
 * (Obj_PushOutOfCells: *hitObject) and, for a move that is not tiny, the world along the way (Collide_SegmentCellsSolid on a segment
 * stretched by the radius, Box_Set / Segment_Length / Segment_PointAt): on a hit the target is pulled back to the
 * contact and slid along it, and the record's push +0x548..+0x550 set from the speed (+0x554..). A hit on a "TL1M"
 * object by a kind 4 / 10 unit does not count. Units other than the own one move only in states 2 / 4 (+0x4f0); kinds 5
 * and 8 skip the tests unless +0x58c is 2. Returns the record's contact counter +0x4f4 (reset to 0, with *hitObject,
 * when nothing was hit; a tiny move keeps it, counting on, or returns 0).
 */
int __cdecl Unit_Move(GearPtr rec, MdlPtr *hitObject, UnitPtr *hitGear, float dx, float dy, float dz,
                         float *x, float *y, float *z);

/*
 * The per-frame movement of the unit record `rec` (the unit at +0): the record's timers (Value_MoveTimed), the stun and
 * burn markers, the drive or air braking, the jump jets and side-steps, the speeds (+0x548..) integrated over the
 * frame ([0x1015dc80]) into a move, the collision tests (Unit_Move), the ground height (Cell_TestPoint) and landing
 * with its fall damage (Damage_Apply), the crash sounds and collision damage (0x1006788c / 0x100680dd), the body
 * height and angles, the crouch / prone / dodge states, the turret / head / aim nodes and the heading vectors
 * (+0xcc / +0xd0).
 *
 * Deviation: the drive speed the side-step reads is 0 when the drive branch did not set it
 * (the original reads its unset local [ebp-0x2c] there, 0 in every call seen with the original code).
 */
void __cdecl Unit_MoveFrame(GearPtr rec);

#endif
