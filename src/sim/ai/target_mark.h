/*
 * Functions of HGSIM.DLL around 0x100c6000..0x100cd000.
 */
#ifndef HG_SIM_UNSORTED_100c_W2H_H
#define HG_SIM_UNSORTED_100c_W2H_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Sets bit 12 of the dword +0xf0 of the object 0x109e8b40[[0x1017b8c8]]. */
void __cdecl Target_MarkCurrent(void);

#endif
