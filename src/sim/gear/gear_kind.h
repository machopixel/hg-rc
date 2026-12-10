/*
 * Functions around 0x10057a4a..0x1005b89b.
 */
#ifndef HG_SIM_UNSORTED_1005_W2L_H
#define HG_SIM_UNSORTED_1005_W2L_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * 0x100 for kind 2..8, 0xd, 0xe, 0x21..0x25 and 0x28; 0x200 for kind 0x1d..0x20; otherwise `other`.
 */
int __cdecl Gear_KindGroup(int kind, int other);

#endif
