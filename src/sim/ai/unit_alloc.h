/*
 * A function of HGSIM.DLL around 0x1002a000 that allocates through Heap_AllocRaw.
 */
#ifndef HG_SIM_UNSORTED_1002_W4V_H
#define HG_SIM_UNSORTED_1002_W4V_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Allocates (not zeroed) sizeof(Unit) bytes (0x29c, 1.2; 1.0 0x2a0), 0x5c more when index is not the player's gear ([0x1017b8c8]), and stores the
 * block in the pointer table 0x109e8b40 at `index`. Returns 1, or 0 when the allocation failed (table untouched).
 */
int __cdecl Unit_AllocBlock(int index);

#endif
