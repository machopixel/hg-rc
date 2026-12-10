/*
 * Leaf functions around 0x100877a5..0x1008cd0a of HGSIM.DLL.
 */
#ifndef HG_SIM_UNSORTED_1008_W2K_H
#define HG_SIM_UNSORTED_1008_W2K_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Returns 0. */
int __cdecl Screen_SetVoodooFormat(void);
/* Stores the dword at 0x1015e9a0 in the dword the pointer at 0x1015e698 points to; returns 0. */
int __cdecl Screen_PublishBuffer(void);

#endif
