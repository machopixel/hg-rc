/*
 * Functions at 0x10007ed5..0x10013eba.
 */
#ifndef HG_SIM_UNSORTED_1000_W5C_H
#define HG_SIM_UNSORTED_1000_W5C_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Formats two lines of 40 characters from the strings at 0x1012dd94 / 0x1012dc50 and shows them on the text screen. */
void __cdecl Mono_ShowBlankWide(void);
/* Adds the two values of Model_GetBlockOffsets and the result of 0x100097d3 to the totals at 0x1015d00c..0x1015d018. */
void __cdecl Mono_AddObjectTotals(MdlPtr obj);
/* If slot `slot` (< 8) resolves and its record's field +0x4f0 is 2: stores 2 / 1 / 5 in the dword table at 0x1012ff58 and calls 0x10016117. */
void __cdecl Debug_SlotAttack(int slot, int unused);
void __cdecl Debug_SlotState1(int slot, int unused);
void __cdecl Debug_SlotState5(int slot, int unused);

#endif
