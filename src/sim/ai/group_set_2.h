/*
 * Functions of HGSIM.DLL in 0x100dxxxx.
 */
#ifndef HG_SIM_UNSORTED_100D_W5Y_H
#define HG_SIM_UNSORTED_100D_W5Y_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * For i = 0..15 calls Group_FindName(i, base + 8 + i * 0x11) (17-byte texts) and clears the dword at g_groups[].unused10 + i * 0x6c.
 */
void __cdecl Group_SetNames(void *base);

#endif
