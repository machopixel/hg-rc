#ifndef HG_SIM_WEAPON_WEAPON_IN_H
#define HG_SIM_WEAPON_WEAPON_IN_H

#include "../util/access.h"
#include <stdint.h>
#include "../ai/ai_better.h"

/*
 * Compares the float at obj+0xd8 with a range taken from a table entry: the
 * lower limit is the float at entry+0x4c, the upper limit is the float at
 * entry+0x50 when the bit with value 0x40 of the dword entry+0x86 is set, else
 * the smaller of that and (int at entry+0x5c) * (float at entry+0x3c).
 * Returns 3 below the lower limit, 2 below the upper limit (a NaN counts as
 * below), 1 when equal to the upper limit, 0 above it.
 */
int __cdecl Weapon_InRange(UnitPtr obj, const void *entry);

#endif
