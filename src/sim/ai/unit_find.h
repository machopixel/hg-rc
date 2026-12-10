#ifndef HG_SIM_AI_UNIT_FIND_H
#define HG_SIM_AI_UNIT_FIND_H

#include "../util/access.h"
#include <stdint.h>
#include "../util/util.h"

/* Index i < dword 0x1015dc64 of the first record of pointer table 0x109e8b40
 * with +8 equal to that of the table entry selected by dword 0x1017b8c8 and
 * +0x10 == value; -1 if none (or that entry is null). */
int __cdecl Unit_FindBySlot(int value);

/* Group `index` of the 0x6c-byte table at g_groups[].leader lists records of the pointer
 * table 0x109e8b40 (count at +4, indices from +0x1c). Copies those whose short at
 * +0x1c has none of the bits 6 (and 0x10 when flag is 0) to out[0..]; returns how
 * many. If dword +8 is set, list entry 4 is also tested and stored at out[4]. */
int __cdecl Group_Members(int index, UnitPtr out[], int flag);

#endif
