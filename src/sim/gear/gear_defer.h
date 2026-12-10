/*
 * Original 0x100530a9 and 0x1005aa45.
 */
#ifndef HG_SIM_UNSORTED_1005_W2E_H
#define HG_SIM_UNSORTED_1005_W2E_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Appends a record to the two parallel arrays at [0x1017d1f8] and [0x1017d1f4] (index
 * [0x101c42a0], which is incremented): the first receives World_AddOffset(a1), the second
 * the result of Slot_AddRecord(a0, ...) with the keys translated by Gear_DeferredKey; then
 * Slot_SetWord stores the low 16 bits of a4 in that new entry. a3 is range-checked (0..8,
 * else 4) but never used.
 */
void __cdecl Gear_DeferPart(const char *a0, int a1, int a2, int a3, uint32_t a4, uint32_t a5,
                          const void *a6, uint32_t a7);

#endif
