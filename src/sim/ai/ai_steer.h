/*
 * Game functions of HGSIM.DLL around 0x10010000..0x1001ffff.
 */
#ifndef HG_SIM_UNSORTED_1001_W13_H
#define HG_SIM_UNSORTED_1001_W13_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Per-frame steering of a unit by its order word +0x1a6. First Unit_SetTargetKey(unit, key), Unit_FallCheck(unit) and the
 * limit f = Unit_KeyRange(key); for unit types Unit_IsVehicleKind accepts, Unit_RestoreSpeed (orders 10, 11) or
 * Unit_SetSpeed(unit, 4000.0f). Order 2: clears the block's (+0x54) bytes +0x26 / +0x28; without a contact
 * (Unit_ContactTest == 0) block +8 = Ai_TurnStep(unit, f) and the heading Ai_HeadingSpeed, else Unit_HeadingError; then
 * Ai_FireTick(unit, heading). Order 4: +0xe8 = fmod(+0xe8 + 180, 360); a type-1 unit whose record word +0x562 has
 * bit 0 clear sets block +0x56 = 1, +8 = 1/128 and runs Ai_HeadingSpeed, else without a contact block +8 = 1/64 and
 * Ai_HeadingSpeed. Orders 5..8 (Unit_AnimTick first) and 13, 14: without a contact block +8 = Ai_TurnStep(unit, f) and
 * Ai_HeadingSpeed; order 5 ends with Nav_AddOwn. Order 15: with an entry index +0x23a >= 0, Unit_StartAction(unit, 5,
 * 0x2201, 0) when Entry_Get has no entry or Ai_CoverStep(unit, entry, unit + 0x228) answers 2. Any other order:
 * block +8 = 0.0125 for side +0x14 == 2, or side 3 owned (+0xc) by the player [0x1017b8c8].
 */
void __cdecl Ai_SteerTo(UnitPtr unit, int16_t key);

#endif
