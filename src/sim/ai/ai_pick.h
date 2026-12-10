/*
 * Functions in 0x1000799a..0x1000ea40.
 */
#ifndef HG_SIM_UNSORTED_1000_W6D_H
#define HG_SIM_UNSORTED_1000_W6D_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Picks the best of the 0x128-byte records of the block obj[0x28] (the selection obj[0x28][0x4fc] steps with
 * Weapon_SelectNext(block, 1) until it is back where it started or all [0x4f8] were tried): every record that
 * Ai_PickReadyWeapon accepts gets a score from its dword +0x20, the bits 0x40 and 1 of its table entry (Weapon_SlotHasFlags),
 * its kind (Ai_KindClass against Target_IsKind9(obj)), the entry's dword +0x78 and Weapon_SlotIsMissile, Target_IsVehicle and bit
 * 0x400 of obj[0xf0]; the last record with the highest score is selected. For a selection of kind 0x16 / 0x14 /
 * 0x10 the float *obj[0x54] grows by 1.875 / 3.75 / 0 (the floats g_sight1Point875, g_sight3Point75, g_sightZeroB), and *flag
 * becomes 1 when (+0x86 & 1) is set in the entry of the last accepted record or of the selected one (*flag is
 * cleared first). Without a pick the selection is put back. Returns 1 when a record was picked.
 */
int __cdecl Ai_PickWeapon(UnitPtr obj, uint32_t *flag);
/*
 * 0 for a null obj. For the selected record (+0x4fc) of the block obj[0x28] and its table entry: 1 when
 * Weapon_InRange(obj, entry) is 0 or 3, when Target_IsKind9(obj) differs from Ai_KindClass(the record's kind), when the
 * record's dword +0x20 is <= 0, or when Ai_BetterWeaponExists(obj, records, record, [0x4f8]) is non-zero; else 0.
 */
int __cdecl Ai_WeaponBlocked(UnitPtr obj);

#endif
