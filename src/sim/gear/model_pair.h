#ifndef HG_SIM_GEAR_MODEL_PAIR_H
#define HG_SIM_GEAR_MODEL_PAIR_H
#include <stdint.h>
#include "../util/util.h"

/* Value paired with `key` in the (key, value) pairs at *0x1017d214, searching
 * from the last of dword 0x1017d20c entries backwards; 0 if none. */
MdlPtr __cdecl Model_PairFind(uint32_t key);

/* B[i] of the last i < dword 0x101c42a0 with A[i] == key, A = *0x1017d1f8, B = *0x1017d1f4; -1 if none. */
int __cdecl Gear_DeferredKey(uint32_t key);

#endif
