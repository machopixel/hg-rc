/*
 * Functions of 0x10074c8f..0x1007d8ba.
 */
#ifndef HG_SIM_UNSORTED_1007_W5A_H
#define HG_SIM_UNSORTED_1007_W5A_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Fills the record obj (the first argument is not used): +0x58 = 2, +0x5c = 3, the strings "mouse" at +0
 * (sprintf with that format) and +0x4c, the text [0x101c49d0] used as a format at +0xc, the four pointers
 * 0x10179d38, 0x10179d50, 0x10179d40, 0x10179d58 at +0x60, +0x64, +0x68, +0x6c and +0x70 = 0. Returns 0.
 */
int __cdecl Input_SetupMouse(uint32_t unused, uint8_t *obj);

#endif
