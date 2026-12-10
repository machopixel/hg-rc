/*
 * Functions of 0x100c0bdd..0x100c6fbd. Most are steps of the per-unit state machines kept in the dword +0x218 of a
 * unit (game logic: their float code is bit exact with SSE2 doubles, no tolerance), plus a few helpers (a segment
 * probe, range checks, a target pick, an octal field parser, stream wrappers).
 */
#ifndef HG_SIM_UNSORTED_100C_W7P_H
#define HG_SIM_UNSORTED_100C_W7P_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* fabs(double) of the DLL's C library (result in st(0)). */
#define W7P_FABS hg_fabs

/*
 * State step: Unit_SetTargetKey(unit, key), Ai_FireTick(unit, Unit_HeadingError(unit)), then by state +0x218: 0: when
 * Ai_ClimbAllowed(unit, 40) and Ai_ShouldClimb(unit) Unit_SetJumpjetEnabled(unit, 1), else Unit_SetJumpjetEnabled(unit, 0), state 1,
 * +0x1fc = 5 when Ai_ClimbAllowed(unit, 20) and Rand_Mod(4) is 0, +0x204 = the clock 0x1015dc78 + 0xb5;
 * 1: past +0x204 state 2 and Unit_SetJumpjetEnabled(unit, 0), else Unit_SetJumpjetEnabled(unit, 1); then Ai_HeadingSpeed(unit);
 * 2: returns 1 when Unit_FallCheck(unit) is not 0. Returns 0 otherwise.
 */
int __cdecl Ai_StateAttack(UnitPtr unit, int16_t key);
/*
 * State step: as Ai_StateAttack up to Ai_FireTick (angle a). Result = 1 when +0x80 or the block's +0x4f4 is set;
 * returned at once in state 2. Else with |a| and the block float +0x534 (s): near = s < |a| < 3 s. When the float
 * +0xd4 is above 1000: Unit_SetJumpjetForward(unit, near when Unit_ClosingRate(unit) is above 36 (+0xd4 above 6000) or 9, else
 * !near), Unit_SetJumpjetEnabled(unit, 1), result 1 when Ai_ClimbAllowed(unit, 40) is 0. Otherwise: the state grows by one when
 * the byte +0x1e of the record +0x54 is set, Unit_SetJumpjetEnabled(unit, 0) and the record's bytes +0x21, +0x22 cleared.
 * The record of the key's unit (pointer table, key & 0xff) is read.
 */
int __cdecl Ai_StateEngage(UnitPtr unit, int16_t key);
/*
 * State step (mode 1): state 1: +0x21c += 10000, Ai_EntryNearPartner(unit, (float)+0x21c, 1) gives an index; state 2
 * with +0x23a = index when 0 <= index < the count g_entries, else state 1. State 2: state 3 when
 * 0x100c45dc(unit, Entry_Get(+0x23a), unit + 0x224) answers 1, else state 1. State 3: state 0, returns 1.
 * Other states: state 0, returns -1. Then Unit_SetTargetKey(unit, word +0x1aa), Ai_FireTick(unit, Unit_HeadingError(unit))
 * and the new state is stored. Returns 0 in the other cases. The key is not used.
 */
int __cdecl Ai_StateSearchNear(UnitPtr unit, int16_t key);
/* The same with mode 2 for Ai_EntryNearPartner. */
int __cdecl Ai_StateSearchFar(UnitPtr unit, int16_t key);
/*
 * State step after Unit_SetTargetKey(unit, key). State 1 -> 2 when the block's +0x514 is above 0 and the float +0xd4
 * is at least 5000 (else -1). State 2: Ai_HeadingSpeed and the record float +8 = 1/64 when 0x100c2ae5(unit) is 0;
 * unless +0xd4 is above 5000: record byte +0x1e = 1, block +0x518 = 1, state 3, +0x204 = clock + 0x5a8. State 3:
 * clears the record byte +0x1e; at +0x204 state 4 (block +0x518 and +0x204 cleared, returns 1), else +0x200 =
 * clock + 0xb5 once the clock reaches it. Other states: -1 (record byte +0x1e and block +0x518 cleared when the
 * byte was 1). Ends with Ai_FireTick(unit, Unit_HeadingError(unit)); returns 0 in the other cases.
 */
int __cdecl Ai_StateCloseIn(UnitPtr unit, int16_t key);
/*
 * As Ai_StateCloseIn, except: state 1 -> 2 when +0x514 is above 0 and the float +0xd4 is not above 1000, with
 * +0x21c = clock + 0x2d4 and the record byte +0x59 = 1; state 2 goes on to 3 when the clock reaches +0x21c;
 * state 3 -> 4 and the other states also clear the record byte +0x59.
 */
int __cdecl Ai_StateBackOff(UnitPtr unit, int16_t key);
/* State step of the record byte +0x56 (1 between the states 2 and 4) with the timers +0x204 and 0x100c2ae5. */
int __cdecl Ai_StateCrouch(UnitPtr unit, int16_t key);
/*
 * Fall check: when the block's +0x510 is not negative and its float +0x540 is not 0: below y 20000 (+0x5c) the
 * flag Unit_SetJumpjetEnabled writes becomes 1 when the block float +0x54c is below -13.73 (double g_stateMinus13Point7308) and 0 when it is
 * above -12.12 (g_stateMinus12Point1154) (else the record +0x54 byte +0x1e is kept); below -16.15 (g_stateMinus16Point1538) the text "%6ld :
 * %2d Mech %2d has exceded fall damage speed." (clock, +8, +4) goes to Debug_FileText. Returns the dword +0x80.
 */
uint32_t __cdecl Unit_FallCheck(UnitPtr unit);
struct Segment;
/*
 * Height probe: Cell_TestPoint at the segment's end point (+0xc..+0x14). When the float g_collide.best[1] is below 0.766
 * or |height - unit float +0x7c| is above 2000, the end point goes to unit +0x24e.. and 1 is returned. Else the
 * same with a copy of the segment shortened to the unit float +0x246 (Segment_Copy, Segment_PointAt); 0 when that
 * does not hold either.
 */
int __cdecl Unit_HeightProbe(struct Segment *seg, UnitPtr unit);
/*
 * Builds the probe segment seg for a move of the unit: the direction entry (dir, or (16 - dir) % 16 for a negative
 * side) of the table g_sideOffsets gives x, y = scale / entry (0 entries kept), turned with the matrix
 * Node_WorldMatrix(unit +0x48) (Mat3x4_TransformPoint); the start is the unit's position, or with flag the point
 * (block float +0x53c - 1, or 1 - it for a negative side) turned the same way. Box_Set fills seg; Segment_ComputeLength
 * when the horizontal length Vec_Length is above 3000, else Segment_Compute.
 */
void __cdecl Unit_ProbeSegment(UnitPtr unit, struct Segment *seg, int side, int16_t dir, float scale, int flag);
/*
 * Line of sight from the unit to height y: Box_Set / Segment_Compute build a segment from (x +0x58, y, z +0x60)
 * to the floats +0xdc..+0xe4, 0x1002dda9(segment, &hit, +4). 1 when nothing is hit; else 1 when the hit's word +2
 * has 0x100 and the unit's +0xf0 has 0x200, or 0x200 and 0x400, and the hit's word +0x24 equals +0xf0 & 0xff; else 0.
 */
int __cdecl Unit_LineOfSight(UnitPtr unit, float y);
/*
 * When +0x26c bit 0 is set, the word +0x25e is 0 and the word +0x1f8 is not 10: a = |Unit_HeadingError(unit)| after
 * Unit_SetTargetKey(unit, word +0x1a8). When a >= the block float +0x534 or (-it >= a and the record float +8 is not 0):
 * Unit_SetJumpjetEnabled(unit, 1) if Ai_ClimbAllowed(unit, 20), +0x80 is set and the record byte +0x1e is 0; otherwise
 * Unit_SetJumpjetEnabled(unit, 0) if +0x264 is 0, the record byte +0x1e is set and +0x80 is set.
 */
/*
 * Side to take (0..7, doubled): with the key word +0x1aa (above 0, group 0x200) the angle Unit_BearingTo(record of
 * key & 0xff, +4 | 0x200) / 45 + 0.5 truncated (8 and above become 0). 0, 1, 7: 1 -> 3, 7 -> 5, 0 -> 2 or 6 by
 * Rand_Mod(2) (the other one when the unit's byte +0x270 + k is set). 2..4 / 5..: the nearest free one (record byte
 * +0x270 + k zero) from 2 up / from 6 down. Returns k * 2; 0 without a key. (1.2 returned it in ax; without a key the
 * unit pointer's upper half was left above a zero ax; the caller keeps only the word.)
 */
int16_t __cdecl Ai_ChooseSide(UnitPtr unit);
/*
 * Picks a target entry for a and b: 0x10033eb3(a's position, c, &list) gives a count; without a list
 * Entry_Nearest(a's position). Else the first entry whose Entry_SideOfLine(a, b, Entry_Get(entry)) holds, or
 * list[Rand_Mod(count)]. -1 when a or b is null.
 */
int __cdecl Ai_PickEntry(UnitPtr a, UnitPtr b, uint32_t c);
/*
 * When 0x1003387d(a, position of the record of the unit's key +0x1aa, the block float +0x53c, out) finds
 * something: unless *slot is 0x80000000 it takes the unit's +0x118 and Nav_Remove(+4, *slot) must not be -1;
 * then *slot = Nav_Add(+4, out[0..2]) | 0x100 after Unit_SetTargetStep(unit, 0x100).
 */
void __cdecl Ai_TakeCover(UnitPtr unit, const void *a, uint32_t *slot);
/*
 * Target in range: Unit_NextTargetSlot(unit, &slot) gives a unit index (0 when -1). When that unit's +0xf0 (group 0x200)
 * or word +0x1aa (group 0x200) names this unit's +4: 0x1000a6f0(it, 1) when it is within 15000 (squared distance
 * against 15000 * 15000), else 0. Otherwise the slot dword +0x20c + 4 * slot = -1 and 0.
 */
int __cdecl Ai_TargetInRangeOwn(UnitPtr unit);
/*
 * Like Ai_TargetInRangeOwn against the other side's units: with the dword 0x1015ec58 every unit of the pointer table
 * (count 0x1015dc64, state +0x14 0 or 1) of another owner (Unit_SideOf) until one answers, else only the unit
 * [0x1017b8c8]; 0x1000aa9e(it, unit, 1) for one within 15000.
 */
int __cdecl Ai_TargetInRangeOther(UnitPtr unit);

#endif
