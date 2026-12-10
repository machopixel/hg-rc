/*
 * Leaf functions of HGSIM.DLL around 0x10050000..0x10060000.
 */
#ifndef HG_SIM_UNSORTED_1005_W2J_H
#define HG_SIM_UNSORTED_1005_W2J_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Copies 26 dwords of the 0x101c4xxx..0x101c5xxx area to fixed places in 0x10144xxx. */
void __cdecl Menu_SetAbortTexts(void);

#endif
