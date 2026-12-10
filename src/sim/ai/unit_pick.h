/*
 * Functions in 0x10011093..0x1001fc18. Most work on the object records of the pointer table
 * 0x109e8b40 (state word +0x1a6, the requested and current action words +0x1a8 / +0x1aa, flags +0x1ae, the
 * float distances +0xd4 / +0xd8); the action handlers are reached through the tables 0x10130e58, 0x10130e98 and
 * 0x10130eb8 of the DLL's data. The last group keeps the queue of
 * sound requests (eight 0x6b-byte slots at 0x1015d1d0, list head [0x1015d528], next pointer at +0x67).
 * Floating point as in sound/mono_show.h.
 */
#ifndef HG_SIM_UNSORTED_1001_W8T_H
#define HG_SIM_UNSORTED_1001_W8T_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library fabs of the DLL on a double, the result in st(0) (0x100fcb70). */
#define W8T_FABS_1001 hg_fabs

/* The handler tables of the DLL's data: by state word (0x10130e58), by action kind (0x10130e98, 16-bit result),
 * by the byte +6 of an action entry (0x10130eb8). */
typedef void(__cdecl *W8tStateFn)(void *obj, uint32_t action);
typedef uint32_t(__cdecl *W8tKindFn)(void *obj, uint32_t key, uint32_t sel);
typedef int(__cdecl *W8tEntryFn)(void *obj, void *entry);

/*
 * Sets up an object record after loading: +0x170 = the 0x18-byte entry obj[4] of 0x10a38a80, clears several
 * fields, +0x246 = 0x10010fbf(obj) (float), Unit_ResetAi, +0x1b2 from the kind +0x14 of record
 * PTRTAB(Group_Leader(obj[8])) (0 for kinds 0 and 1); for objects of kind 2 or 3 also Unit_SetActionSet, the byte and
 * word settings +0x1b6..+0x1d2 from +0x188..+0x196 (zeros replaced by defaults 1, 250, 250, 250, 1, 0, 5; the
 * three times are then multiplied by 100), Radio_SetVolume for the player's group, Ai_SetupStance and Ai_Reset.
 */
void __cdecl Unit_SetupAfterLoad(UnitPtr obj);

/*
 * Per-tick update of an object (once per tick count [0x1015dc78], kept in +0x19c): objects of kind 2 (or 3 of
 * the player [0x1017b8c8]) run Unit_RunActions and, when that finds nothing, the state handler of table
 * 0x10130e58; then Unit_SetTargetKey(obj, word +0x1aa) and Unit_AimRayIf8. Others only do the bookkeeping in the code.
 */
void __cdecl Unit_AiTick(UnitPtr obj);

/*
 * Goes through the action list obj[0x170] (pointers to entries: word +0 kind, +2, +4, +9 codes for
 * Action_ResolveKey, +6 handler byte, +7 action): the first entry whose kind handler (table 0x10130e98, kinds 0..7)
 * gives a non-zero word (or that matches word +0x1a0 / +0x1a2) and whose entry handler (table 0x10130eb8) agrees
 * is started with Unit_StartAction; returns 1 then, 0 at the end of the list. Calls Unit_AnswerAttack first.
 */
int __cdecl Unit_RunActions(UnitPtr obj);

/*
 * Answers an attack (key Unit_FindAttacker(obj)) of obj: unless flag 1 of +0x1ae, the key -1, obj already on that
 * target in state 8 or 2/3: with +0x1dc a found partner (Unit_PickTargets) is started or the key dropped; then obj
 * and the other members of its group (Group_Members, up to 8) that are not the player's, not obj and not in state
 * 2/3 on that key are started with Unit_StartAction(member, 2, key, 1).
 */
void __cdecl Unit_AnswerAttack(UnitPtr obj);

/* Table 0x10130e98 kind 3: Unit_PickNearestTarget with sel (sel 0: trunc(Unit_KeyRange(key) / f[0x10111108])) plus the
 * state-7 follow-ups of the code; returns the 16-bit result (only ax is read by the caller). */
uint16_t __cdecl Unit_PickNearestByRange(UnitPtr obj, int16_t key, int16_t sel);

/* Table 0x10130e98 kind 1: of the targets Unit_SelectTarget(obj, key, ..) with Group_KeyAllowed(obj[8], t, 2) == 0 and
 * Unit_SetTargetKey(obj, t) the one with the smallest trunc(obj[0xd4]) below sel * 100 (sel -3: 100000000); 0 if none.
 * Only ax is defined. */
uint16_t __cdecl Unit_PickNearestTarget(UnitPtr obj, int16_t key, int16_t sel);

/* Table 0x10130e98 kind 2: as Unit_PickNearestTarget with the largest trunc(obj[0xd8]) above the limit (sel -3: 0, -4:
 * obj[0x1d2], -2: obj[0x1ce], 0: trunc(Unit_KeyRange(key)), else sel * 100). Only ax is defined. */
uint16_t __cdecl Unit_PickFarthestTarget(UnitPtr obj, int16_t key, int16_t sel);

/*
 * Picks targets for obj (see the code): *near = the nearest target t (trunc obj[0xd4]) that Unit_SetTargetKey accepts,
 * *other the nearest without bit 0x200 or one of kind 0x200 not taken by a group member; both are dropped when
 * Unit_PickNearestTarget(obj, t, sel) gives 0. Returns the group member found on the target (or 0).
 */
UnitPtr __cdecl Unit_PickTargets(UnitPtr obj, int16_t key, int16_t sel, int16_t *other, int16_t *near);

/* Table 0x10130e98 kind 7: Unit_PickTargets with the limit sel (-2: obj[0x1ce] / 100, -1: obj[0x1ca] / 100, 0: from
 * Unit_KeyRange); returns its *other when obj[0x1dc] is set, else its *near; 0 when +0x1ae has bit 0 or 1. */
uint16_t __cdecl Unit_PickGroupTarget(UnitPtr obj, int16_t key, int16_t sel);

/* The float step of obj against the limit (see the code; constants 0x10111100..0x10111148); returned in st(0). */
float __cdecl Ai_TurnStep(UnitPtr obj, float limit);

/* Ends the current action of obj according to its state word +0x1a6 (see the switch), clears bit 0x10 of +0x1ae
 * and ors in the kept bits. */
void __cdecl Unit_EndAction(UnitPtr obj);

/* Starts action sel (when listed for obj, Unit_HasActionKey) with key on obj: Unit_PushOrder or Unit_ClearOrders by flag,
 * Unit_EndAction, the action words +0x1a8 / +0x1aa from Unit_ResolveKey, 0x1001484e and Unit_RebuildActions. */
void __cdecl Unit_StartAction(UnitPtr obj, int16_t sel, int16_t key, int flag);

/* Starts action sel on the group members Unit_SelectTarget(obj, key, ..) of kind 0x200 (see the code); returns the
 * number skipped (only ax is defined). */
uint16_t __cdecl Group_StartAction(UnitPtr obj, int16_t key, int16_t sel, int16_t other);

#endif
