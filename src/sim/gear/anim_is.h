/*
 * Leaf functions of HGSIM.DLL from 0x10010145..0x1001c618.
 */
#ifndef HG_SIM_W2G_1001_H
#define HG_SIM_W2G_1001_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* 1 when the low byte of v is one of 4..8, 13, 17, 21, 23, 24, 25, else 0. */
int __cdecl Anim_IsMoveCode(uint32_t v);

#endif
