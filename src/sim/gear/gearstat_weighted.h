/*
 * Functions of HGSIM.DLL at 0x1004c5c1 and 0x1004e6a2. Floating point is done as the original's x87 did it (see
 * util/util_defs.h).
 */
#ifndef HG_SIM_UNSORTED_1004_W3Q_H
#define HG_SIM_UNSORTED_1004_W3Q_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Let n_k = GearWord_Field0PlusE / c573 / c584 / c595 / c5a6 (word) for k = 0..4 and R(i) the 0x98-byte
 * records at 0x10124eb8 (int +0, float +4). sum = dword at 0x101116b2 + 0xaa * a, plus the int
 * of R(n_k) for each k; the result is Render_Ftol of (float)sum multiplied, one float rounding
 * after each step, by the float of R(n_0) .. R(n_4).
 */
int __cdecl GearStat_Weighted(int a, unsigned word);

#endif
