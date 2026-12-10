/*
 * Leaf functions around 0x100987e6..0x1009e5b9 of HGSIM.DLL.
 */
#ifndef HG_SIM_UNSORTED_1009_W2K_H
#define HG_SIM_UNSORTED_1009_W2K_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The dword at +0x64 of the record the pointer at 0x1015d1b8 points to. The argument is not used. */
uint32_t __cdecl Settings_GetWord64(uint32_t unused);

#endif
