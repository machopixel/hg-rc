/*
 * Leaf functions of HGSIM.DLL from 0x100b3547..0x100b65b2.
 */
#ifndef HG_SIM_W2G_100B_H
#define HG_SIM_W2G_100B_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Copies six dwords: 0x10150634, 0x1015064c, 0x10150660, 0x10150674, 0x10150688, 0x1015069c = those at 0x101c47bc, 0x101c45e4, 0x101c4858, 0x101c4f90, 0x101c4758, 0x101c4fd8. */
void __cdecl Menu_SetAudioTexts(void);

#endif
