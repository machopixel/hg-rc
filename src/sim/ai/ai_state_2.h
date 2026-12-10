/*
 * Functions of HGSIM.DLL at 0x100c0670..0x100cfd28.
 *
 * "unit" is an entity of the pointer table 0x109e8b40 (PTRTAB): +4 id, +8 bit number, +0x28 block, +0x54 record
 * (float +8), +0x58/+0x5c/+0x60 position, +0xd4 float, +0xf0 selection (low byte index, 0xf00 kind 0x100 /
 * 0x200 / 0x400, 0x1000 flag), +0x118, +0x1a8/+0x1aa words, +0x1fc, +0x204 time, +0x218 state, +0x21c counter,
 * +0x23a entry index. The x87 arithmetic of the originals runs with 53-bit precision (control word 0x27f, the
 * one the game sets), so it is done here in double with every float store kept where the original rounds:
 * the results are the same bit for bit.
 *
 * Callees (original addresses): 0x100c2ae5 (unit) -> int 0x1001412d (unit, float) -> float in st(0) 0x1000a6f0 (unit,
 * int) -> int 0x100cada2 (who, index, flags) -> int 0x10064824 (record, two out pointers) -> int 0x100fcb30 (double,
 * double) -> x87 result (fmod), stored as float by the callers 0x100fca04 (double) -> x87 result (sqrt) 0x1008486e
 * (float, float) -> float in st(0); 0x10084766 (float) -> float in st(0) 0x100652e8 (x, y, text, record), 0x100619a0
 * (5 arguments) 0x100fe830 (buffer, size, count, stream) -> count (fread); 0x100feb20 (stream, offset, origin)
 * (fseek) 0x100ba7d5 (name, extension, out) -> resource; 0x100f2f01 / 0x100f1e10 / 0x100ecea6 (six arguments)
 */
#ifndef HG_SIM_UNSORTED_100C_W8Z_H
#define HG_SIM_UNSORTED_100C_W8Z_H


#include "../util/access.h"
#include <stdint.h>
#include "../files/crt_f.h"
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

typedef int(__cdecl *W8zUnitFn)(void *unit);
typedef float(__cdecl *W8zUnitFloatFn)(void *unit, float f);
typedef int(__cdecl *W8zUnitIntFn)(void *unit, int flag);
typedef int(__cdecl *W8zPickFn)(int who, int index, uint32_t flags);
typedef int(__cdecl *W8zRecordOutFn)(void *record, void *a, void *b);
typedef float(__cdecl *W8zFmodFn)(double x, double y);
typedef double(__cdecl *W8zSqrtFn)(double x);
typedef float(__cdecl *W8zAngle2Fn)(float a, float b);
typedef float(__cdecl *W8zAngle1Fn)(float a);
typedef void(__cdecl *W8zLabelFn)(int x, int y, const char *text, void *record);
typedef void(__cdecl *W8zView5Fn)(uint32_t a, uint32_t b, void *rec, uint32_t c, uint32_t d);
typedef uint32_t(__cdecl *W8zReadFn)(void *buf, uint32_t size, uint32_t count, void *stream);
typedef int(__cdecl *W8zSeekFn)(void *stream, int32_t offset, int origin);
typedef uint32_t(__cdecl *W8zResourceFn)(const char *name, const char *ext, void *out);
typedef void(__cdecl *W8zText6Fn)(uint32_t a, uint32_t b, uint32_t c, uint32_t res, void *text, void *out);
typedef void(__cdecl *W8zCallbackFn)(void *obj, uint32_t value);

#define W8Z_CALL_100fcb30 hg_fmod
#define W8Z_CALL_100fca04 hg_sqrt

/* ---- unit states (the unit's words +0x1a8 / +0x1aa go to Unit_SetTargetKey) ---- */
/*
 * Sets the unit's key, then (when 0x100c2ae5 says 0) stores 0x1001412d(unit, Weapon_RangeOf(unit)) in the record's
 * float +8 and hands Ai_HeadingSpeed to Ai_SetTurnSpeed, else takes Unit_HeadingError. The limit is the int +0x278 as a
 * float, at most the float [g_state4500] (else 4500); +0xd4 below it sets +0x1fc to 10. Calls Ai_FireTick with
 * the float; for a unit with dword +0 = 1 where that and 0x1000a6f0(unit, 1) give 0, stores
 * 0x1001412d(unit, limit + [g_state50]) in the record's float +8.
 */
void __cdecl Ai_MoveToRange(UnitPtr unit, short key);
/*
 * Sets +0x21c to 1 when it is 0, the record's float +8 is within [g_stateTiny] of [g_stateZero] (after
 * 0x1001412d(unit, 4000) when 0x100c2ae5 says 0) and |Unit_HeadingError| is above the double [g_state5B]. With
 * +0x21c = 1: Ai_SetTurnSpeed of Unit_HeadingError or Ai_HeadingSpeed (cleared record float when it says 0), and +0x21c
 * back to 0 once +0xd4 is above [g_state4500].
 */
void __cdecl Ai_StateHold(UnitPtr unit, short unused);
/*
 * Sets the key; 0x1001412d(unit, 5500) into the record float (when 0x100c2ae5 says 0); returns 1 when
 * Unit_ClosingRate / [g_state7Point7] (1.0 below [g_stateOne]) times [g_state8000] is at least +0xd4.
 */
int __cdecl Ai_StateApproach(UnitPtr unit, short key);
/*
 * Sets the key; stores 0x1001412d(unit, 0) in the record float when 0x100c2ae5 says 0 or Target_NodeOfKey(key)
 * equals +0x24a; returns 1 (and sets the record byte +0x4c) unless +0xd8 is above [g_state2000].
 */
int __cdecl Ai_StateFollow(UnitPtr unit, short key);
/* 0x1001412d(unit, 3000) into the record float when 0x100c2ae5 says 0; 1 unless +0xd4 is above [g_state3000]. */
int __cdecl Ai_StateGuard(UnitPtr unit, short unused);
/* Like Ai_StateGuard, with a timed Nav_ClearOwn / Nav_AddAround step first; ends with Unit_SetTargetStep; returns 0. */
int __cdecl Ai_StatePatrol(UnitPtr unit, short unused);
/* Like Ai_StateGuard; when +0xd4 is not above the limit: Nav_ClearOwn and Nav_Reach or a key change. 0. */
int __cdecl Ai_StateWaypoint(UnitPtr unit, short unused);
/* State machine on +0x218 (1 pick an entry with Ai_PickEntry, 2 run Ai_CoverStep, 3 done): 0, 1 or -1. */
int __cdecl Ai_StatePickEntry(UnitPtr unit);
/* State machine on the nibbles of +0x218 (Ai_CoverLook / Ai_CoverStep steps with timers in +0x204). */
int __cdecl Ai_StateCover(UnitPtr unit);
/*
 * State 1: the partner is the entity of the low byte of +0x1aa; the point partner + [g_state8000] * the
 * normalised (Vec_Normalise) product (0, s, 0) x (unit - partner), with s = +-1 from Rand_Mod(2), goes to
 * Nav_Add; its answer (with 0x100) to Unit_SetTargetStep and state 2, or -1. State 2: 0x1001412d(unit, 2000)
 * into the record float and back to state 1 unless +0xd4 is above [g_state2000]; other states (or 0x100c2ae5
 * not 0) give -1 and copy +0x1aa to +0x1a8 after Nav_Remove.
 */
int __cdecl Ai_StateEscort(UnitPtr unit, short unused);
/*
 * Checks the entry: 2 when Entry_MatchesUnit rejects it, else Ai_TakeCover, the key +0x1a8, the record float from
 * 0x1001412d(unit, 1000) (when 0x100c2ae5 says 0); returns 1 (record float cleared) unless +0xd4 is above
 * [g_stateThousand].
 */
int __cdecl Ai_CoverStep(UnitPtr unit, void *entry, uint32_t *slot);
/*
 * Returns 0x1000a6f0(unit, 1) when it is not 0. Else, when |Ai_HeadingSpeed| is below [g_stateTen] (or NaN): the
 * direction is 0 for a negative *slot, 1 for a positive one; a zero *slot becomes [0x1015dc78] + 0x16a, negated
 * unless Rand_Mod(2) (which is the direction) is not 0. Calls Unit_SetStraffe(unit, direction) and returns 1
 * (*slot cleared, Unit_SetStraffe(unit, 2)) when [0x1015dc78] is above the size of *slot, else 0.
 */
int __cdecl Ai_CoverLook(UnitPtr unit, void *entry, int32_t *slot);
/*
 * Applies the unit's selection +0xf0 (kind 0x100 / 0x200 / 0x400) through Nav_Check / 0x100cada2 /
 * Target_CheckObject and marks the target (bits in the target's words, 0x1017e5ac for the current unit). Returns 0
 * (and sets 0x1000 in +0xf0) when the selection is not valid, else 1.
 */
int __cdecl Unit_ApplySelection(UnitPtr unit);
/* Takes the record [0x1017e678] as the current unit's new selection when it is valid; sets [0x1017e5b0]. */
void __cdecl Target_TakePending(void);
/*
 * For the unit u = *pp with the bit of value 4 in +0x26c, when Rand_Mod(3) is not 0 and the type of rec
 * ([rec+4], table g_weaponDefs, 0xd6 bytes) has bit 0 in its dword +0x86: takes the unit's selection (+0xf0, or
 * its word +0x1aa with 0x200); only kind 0x200 with an index that is not 0 and an entity whose +0x1fc is not 4
 * goes on. The entity becomes the target directly for units of type +0x14 = 2 (or 3 when +0xc is the current
 * one); else when 0x10064824(pp, ..) and View_TransformPoint of its position accept it and fmod([pp+0x1c] + [u+0xec],
 * 360) is inside (-3, 3) and fmod(Unit_HeadingError(u), 360) inside (-15, 15) (NaN passes these tests). With a target
 * that Ai_ClimbAllowed(target, 0x41) accepts and Rand_Mod(3) not 0: tries Unit_ProbeSegment to both sides
 * (Rand_Mod(2) picks the first) with the direction ((trunc(Unit_BearingTo / [g_state90]) + 1) % 4) * 4 until
 * Collide_SegmentCells finds nothing, then sets +0x1fc = 11 and +0x218 = direction. Finally +0x1fc -1 becomes 4 when
 * +0x26c has the bit of value 2.
 */
void __cdecl Ai_AimWeapon(WSlotPtr rec, GearPtr pp);

#endif
