/*
 * Functions of 0x10098f30..0x1009d8b9.
 */
#ifndef HG_SIM_UNSORTED_1009_W5A_H
#define HG_SIM_UNSORTED_1009_W5A_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * With the low nibble n of a: when n is 0 or 3 and bit 0 of [0x1014caf8] is set calls
 * 0x10098f8c((a & 0xff0) >> 4, b, c, d, 0).
 */
void __cdecl Debug_TextIfOn(uint32_t a, uint32_t b, void *c, uint32_t d);

#endif
