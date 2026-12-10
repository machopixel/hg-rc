#ifndef HG_SIM_WEAPON_WEAPON_RANGE_2_H
#define HG_SIM_WEAPON_WEAPON_RANGE_2_H

#include "../util/access.h"
#include <stdint.h>

/*
 * 5000.0f when obj is NULL or its block (+0x28) has dword +0x4fc == -1; else, with rec = the 0x128-byte record
 * number block[0x4fc] of the array at block+0x84 and k = rec[4], (float at g_weaponDefs + 0xd6 * k + 0x50 plus the float at +0x4c) * float g_stateHalf.
 * The original returns it in st(0).
 */
float __cdecl Weapon_RangeOf(UnitPtr obj);

#endif
