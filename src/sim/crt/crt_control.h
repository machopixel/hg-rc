/*
 * Functions of HGSIM.DLL around 0x10100000..0x10109000.
 */
#ifndef HG_SIM_UNSORTED_1010_W2H_H
#define HG_SIM_UNSORTED_1010_W2H_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Dword 0x101596f8 = value. */
void __cdecl Crt_SRand(uint32_t value);
/* Clears the 0x101 bytes at 0x1017eac0 and the dwords 0x1017ebc4, 0x1017ebc8, 0x1017ebd0, 0x1017ebd4, 0x1017ebd8; returns 0. */
int __cdecl Crt_SetSbcs(void);

#endif
