/*
 * Two leaf functions of HGSIM.DLL (0x10076689, 0x10079ecd).
 */
#ifndef HG_SIM_UNSORTED_1007_W2K_H
#define HG_SIM_UNSORTED_1007_W2K_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Walks the list from the pointer at 0x1015dc14 (next at +0x14) and returns the dword at +0xc of the first node whose dword at +4 is 1; 0 if there is none. */
void *__cdecl Screen_FindActive(void);

#endif
