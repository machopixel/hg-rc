/*
 * Functions of HGSIM.DLL from around 0x10010000..0x10015000.
 */
#ifndef HG_SIM_UNSORTED_1001_H
#define HG_SIM_UNSORTED_1001_H

#include <stdint.h>
#include "../util/access.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * 1 + (the signed word at +0xa of the block at +0x19c of the table-0x109e8b40
 * record that Unit_FindBySlot(value) finds); 0 when value >= 8 or nothing is found.
 */
int32_t __cdecl Unit_SlotOrder(int32_t value);
/* Bit 0 of the 16-bit word at +0x562 of the record that obj[0x28] of the table-0x109e8b40 entry Group_Leader(obj[8]) points to. */
int32_t __cdecl Group_LeaderBit0(UnitPtr obj);

#endif
