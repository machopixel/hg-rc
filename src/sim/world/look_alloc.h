/*
 * Two functions of HGSIM.DLL around 0x100da000 that allocate and free the heap blocks of the default look-up tables.
 */
#ifndef HG_SIM_UNSORTED_100D_W4V_H
#define HG_SIM_UNSORTED_100D_W4V_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Allocates (not zeroed, then cleared) the 0x60-byte block [0x1017e6bc] and the 0x48-byte block [0x1017e6c0], links the
 * second to the first (+0x44), clears +0x40 of the first and names them "DEFAULT_MLUT" (first, at +0) and "DEFAULT_TLUT"
 * (second, at +0x20).
 */
void __cdecl Look_AllocLists(void);

#endif
