/*
 * Functions around 0x100b534b..0x100bf23f: releasing the object of a
 * 0x88-byte table entry, a string cut, and the choice of a value from a
 * 0x12-byte-record table with Rand_Mod.
 */
#ifndef HG_SIM_UNSORTED_100B_W2L_H
#define HG_SIM_UNSORTED_100B_W2L_H

#include "../util/access.h"
#include "../data/aikeys.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * table: short count at +0, dword pointer at +4 to that many records of 0x12 bytes whose first short is a key. Index
 * of the first record whose key equals the short `key`, or -1. (1.2 returned it in ax with leftovers above: the
 * record pointer's upper half, or the count's sign; its one caller, 0x100a6888, keeps only ax.)
 */
OrderRow __cdecl Ai_FindOrderRecord(const void *table, int key);
/*
 * table = dword obj+0x27c, with a short count at +0 and a pointer at +4 to records of 0x12 bytes (a key short at +0,
 * a short n at +2, n shorts from +4). With the short obj+0x1fa equal to -1: the key short of record Rand_Mod(count -
 * short table+2), taken as a 16-bit index. Otherwise the record is the one that Ai_FindOrderRecord(table, short
 * obj+0x1fa) finds (record 0 if none) and the result is its short number Rand_Mod(n) from +4. (1.2 returned it in ax
 * with leftovers above: the table pointer's or the Rand_Mod result's upper half; its one caller, 0x100a6956, keeps
 * only ax.)
 */
AiOrderKey __cdecl Ai_OrderKey(UnitPtr obj);

#endif
