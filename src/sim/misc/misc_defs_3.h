/*
 * Functions of HGSIM.DLL in 0x1007xxxx.
 */
#ifndef HG_SIM_UNSORTED_1007_W2F_H
#define HG_SIM_UNSORTED_1007_W2F_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Only when the dword 0x1015ec58 is non-zero and the byte at +0xa of the structure
 * pointed to by 0x1017b8c4 is 0. Looks at the objectives of side [g_ownSide]
 * (g_missions): when exactly one is visible and a visible one has category 2, it scores each row r of the 8x8 word matrix at 0x1016552c
 * (sum of the row, the diagonal element subtracted) and stores in the dword
 * 0x101655ac the row with the best score: -2 on a tie with the best so far at
 * the time, 0 when no row beats -32767.
 */
void __cdecl Match_FindLeader(void);
/* Returns 1. */
int __cdecl Objective_IdAdded(void);

#endif
