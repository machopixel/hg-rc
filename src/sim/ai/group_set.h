/*
 * Functions at 0x1005264d and 0x1005af06.
 */
#ifndef HG_SIM_UNSORTED_1005_W5C_H
#define HG_SIM_UNSORTED_1005_W5C_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Takes the second argument of Group_SetProfile. */

/* Records a (< 16) and b (< 32): stores b in the dword at g_groups[].profile + a*0x6c and copies the 0x74-byte entry b of 0x109b68e0 to entry a of 0x109b8420 (calls 0x100203b8(b) first when a equals [g_ownSide]). */
void __cdecl Group_SetProfile(int a, int b);

#endif
