/*
 * Functions of HGSIM.DLL around 0x10007000..0x10009500.
 */
#ifndef HG_SIM_UNSORTED_1000_W2H_H
#define HG_SIM_UNSORTED_1000_W2H_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Resets two record tables: 512 groups of 32 records of 0x18 bytes at 0x10a51ac0
 * (byte +0, word +0x10 and dword +0x14 cleared) and 512 records of 0xe bytes at
 * 0x10ac1b00 (word +0 = 0xffff, words +2/+4/+6 = 0, word +8 = 0xfffe, dword +0xa =
 * 0xffffffff), then clears the dwords 0x1012da30, 0x1015cfe0, 0x1015cfe4 and 0x1015cfe8.
 */
void __cdecl Texture_ResetAll(void);

#endif
