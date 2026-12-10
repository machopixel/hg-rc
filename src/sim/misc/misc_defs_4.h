/*
 * Functions of HGSIM.DLL around 0x10083000..0x10090000.
 */
#ifndef HG_SIM_UNSORTED_1008_W2H_H
#define HG_SIM_UNSORTED_1008_W2H_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Reads the dwords obj+4, +8, +0xc and +0x10 (the original builds a table of
 * four rectangles from them on its stack, which it never uses) and returns nothing.
 */
void __cdecl Pane_TouchRect(const void *obj);

#endif
