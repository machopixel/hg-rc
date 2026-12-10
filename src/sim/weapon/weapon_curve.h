#ifndef HG_SIM_WEAPON_WEAPON_CURVE_H
#define HG_SIM_WEAPON_WEAPON_CURVE_H
#include <stdint.h>
#include "../ai/list_for.h"

/*
 * Table of `count` (dword 0x1015d0a0) records of 0xa8 bytes at 0x10a3a600: dword +0 = kind,
 * 20 floats from +8 (ascending thresholds), 20 dwords from +0x58. Finds the record of `kind`
 * and the first threshold that is not below `value`; *out = the dword before that slot (the
 * first one when it is the first threshold; the last one when every threshold is below).
 * For a threshold hit, when the dword g_weaponDefs +0x10 + 0xd6 * kind is 0x45, *out is also
 * replaced by (float)Rand_Mod(10) + *out, and by 45.0f when that is above the float
 * at g_sight45. Returns 1. When there is no record for `kind` the value is not a clean 0: it is the count (if not positive) or the
 * address behind the last record, as the original leaves it.
 */
void __cdecl Weapon_CurveLookup(int kind, float value, float *out);

#endif
