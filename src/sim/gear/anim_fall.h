/*
 * Functions of HGSIM.DLL from 0x10041e61..0x1004f1df.
 */
#ifndef HG_SIM_W2G_1004_H
#define HG_SIM_W2G_1004_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The group of a code (low byte): 0..8 -> 0, 10..13 -> 1, 14..17 -> 2, 18..21 -> 3, anything else -> 4. */
int __cdecl Anim_FallGroup(int code);

#endif
