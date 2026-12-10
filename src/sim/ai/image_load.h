/*
 * Functions of HGSIM.DLL in 0x1001xxxx.
 */
#ifndef HG_SIM_UNSORTED_1001_W3T_H
#define HG_SIM_UNSORTED_1001_W3T_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Sets up obj from a record of the table at the pointer in 0x10130cd4 (0x1c
 * bytes each, number in the signed byte obj+0x1b9) and the byte obj+0x1b8
 * (0, 1 or 2) and calls Weapon_SelectGroup(*(obj+0x28), 0) when the record's dword
 * +8 (stored at obj+0x1c2) is not zero.
 */
void __cdecl Ai_SetupStance(UnitPtr obj);

/*
 * Float from a 16-bit key: group 0x100 of the key reads the float at
 * 0x109a8650 + 0x54 * (key & 0xff), group 0x200 gives 100.0, group 0x400 gives
 * 10000.0, any other group 100.0. A value below 100.0 (or NaN) becomes 100.0.
 * The float is returned in st(0).
 */
float __cdecl Unit_KeyRange(int16_t key);

/*
 * The float obj+0xe8 (obj+0x110 when obj+4 is the player index 0x1017b8c8 and
 * the owner obj+0x28 has a nonzero dword at +0x50c) minus the float obj+0x68,
 * moved into -180..180 by one step of 360. Returned in st(0).
 */
float __cdecl Unit_HeadingError(UnitPtr obj);

#endif
