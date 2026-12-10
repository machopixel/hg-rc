/*
 * Functions of 0x1001042f..0x1001f3ac.
 */
#ifndef HG_SIM_UNSORTED_1001_W5A_H
#define HG_SIM_UNSORTED_1001_W5A_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Without any of the bits 0xf000 in key: key as an unsigned 16-bit value. Otherwise calls
 * 0x100135d4(obj, key, -3, &a, &b) (two 16-bit outputs) and returns a, zero extended, when the word at
 * obj + 0x1a6 is 2 and the dword at obj + 0x1dc is not zero, otherwise b, sign extended.
 */
int __cdecl Unit_ResolveKey(UnitPtr obj, int16_t key);
/*
 * After Nav_ClearOwn(obj): asks 0x100529a2(obj[4]) for three values and, when that succeeds, looks the
 * record up with Nav_Add(obj[4], a, b, c). When one is found (not -1): sets bit 0 in the word
 * at 0x109a8664 + 0x54 * index, stores obj[4] | 0x200 in the dword at 0x109a8648 + 0x54 * index and
 * puts index | 0x100 into the word obj + 0x1a8.
 */
void __cdecl Nav_AddOwn(UnitPtr obj);

#endif
