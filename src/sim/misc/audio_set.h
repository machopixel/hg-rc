/*
 * Functions of HGSIM.DLL in 0x1002xxxx.
 *
 * The three setters share the dwords 0x1013b98c and 0x1013b990 and hand the
 * value on to Palette_SetBrightness (the display driver method). Their first argument
 * is unused; the second is multiplied by 15 / 65536 and rounded to nearest
 * (the 64-bit product shifted right by 16, plus the last bit shifted out).
 */
#ifndef HG_SIM_UNSORTED_1002_W3T_H
#define HG_SIM_UNSORTED_1002_W3T_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

#endif
