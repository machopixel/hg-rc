/* Original 0x1005a138: freeing a design record. The unused pilot record functions (0x1005b026, 0x1005b112,
   0x1005b14e) were deleted. */
#ifndef HG_SIM_UNSORTED_1005_W4U_H
#define HG_SIM_UNSORTED_1005_W4U_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

struct DesignRecord;
/*
 * Frees a record and its three blocks (pointers at +0x88, +0xc8 and +0xd0, each only when not 0). While it does so
 * the game heap handle 0x1017b8f8 is replaced by the handle 0x1017b910 when that is not 0, and afterwards by the
 * handle 0x1017b900 (whatever it was before).
 */
void __cdecl Model_FreeRecord(struct DesignRecord *record);

#endif
