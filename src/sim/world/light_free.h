/*
 * An entry pool of HGSIM.DLL around 0x100570f1..0x100585b3.
 *
 * Entries are 0x4c bytes, from 0x109b16e0, [0x109b0eac] of them. A doubly
 * linked list (first [0x101668d0], last [0x101668d4]; next at +0, previous at
 * +4) holds some of them. A stack of entry numbers at 0x109b12c0 has its top
 * index in [0x109b0eb0]: a push needs top != count - 1, a pop needs top >= 0.
 * Field +0xc of an entry is the number the stack functions return; +0x44 is a
 * limit (-1 for none) and +0x48 a count that Light_TickTimers advances by
 * [0x1015dc80].
 */
#ifndef HG_SIM_W2G_1005_H
#define HG_SIM_W2G_1005_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

#endif
