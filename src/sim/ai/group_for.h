#ifndef HG_SIM_AI_GROUP_FOR_H
#define HG_SIM_AI_GROUP_FOR_H

#include "../util/access.h"
#include <stdint.h>
#include "../misc/group_for.h"

/*
 * Over the first [0x1015dc64] records of the pointer table 0x109e8b40: for each record whose dword +8 is `group`
 * and whose unsigned short +0x1aa has none of the bits 0xf000, has bit 0x200 and has 0xff-masked low byte equal to
 * `low`, that short becomes (value | 0x200) truncated to 16 bits.
 */
void __cdecl Group_ForEachMember(int group, int low, unsigned value);

/* p = dword obj+0x28; dword obj+0x23e = dword p+0x588; dword p+0x58c = 2. */
void __cdecl Unit_RestoreSpeed(UnitPtr obj);

#endif
