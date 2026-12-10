/*
 * Functions of the C runtime that is linked into HGSIM.DLL (0x10107080, 0x101077f0, 0x1010c940).
 */
#ifndef HG_SIM_UNSORTED_1010_W2K_H
#define HG_SIM_UNSORTED_1010_W2K_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * File handle table lookup: 0 when handle >= the dword at 0x10ac385c; otherwise
 * the flag byte at +4 of the 8-byte slot (handle & 31) in block (handle >> 5) of
 * the pointers at 0x10ac3720, masked with 0x40.
 */
uint32_t __cdecl Crt_IsATty(unsigned handle);

#endif
