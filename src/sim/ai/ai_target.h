/*
 * Functions in 0x100071fb..0x1000cfe2. Floating point follows the original x87 code with the game's control word
 * (53-bit precision): every intermediate is a double, and only a store to a float rounds to float (see
 * world/bits_of.h for the FCOM idioms).
 */
#ifndef HG_SIM_UNSORTED_1000_W7L_H
#define HG_SIM_UNSORTED_1000_W7L_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library sqrt of the DLL (0x100fca04), on a double; the result comes back in st(0). */
#define W7L_SQRT_1000 hg_sqrt

/*
 * *a and *b = 10.0, or (when the dword +0xf0 of obj[0] has bit 0x200) the float from 0x1008486e(the float
 * +0x53c of the block +0x28 of record PTRTAB(that dword & 0xff), the float +0xd8 of obj[0]) limited as in the
 * code (floats g_sightHundred..g_sightThree: 10.0 or 3.0 outside). Both are then scaled by the float g_sightOnePointTwo when
 * dword [obj[0]] is 1 and obj+0x4fc equals obj+0x5fb, or else by the float g_sightOneAndHalfB when
 * Weapon_SlotHasFlags(obj, obj+0x4fc, 1) is non-zero.
 */
void __cdecl Ai_TargetRanges(GearPtr obj, float *a, float *b);

/*
 * Builds the table of 0xa8-byte records at 0x10a3a600 (count +1 in [0x1015d0a0] per record) from the 0x2e
 * entries of 0xd6 bytes at g_weaponDefs that have bit 0x40 in their dword +0x86: dword +0 = entry number, 20
 * angle steps at +0x58 and 20 values at +8 computed with the lookup 0x10084766 from the entry's dword +0x38,
 * floats +0x3c and the constants at 0x1013abc0, g_sightTwenty..g_sightTwoPointTwo (entries with +0x10 == 0x45 use other
 * steps and an extra offset and scale).
 */
void __cdecl Ai_BuildWeaponTable(void);

#endif
