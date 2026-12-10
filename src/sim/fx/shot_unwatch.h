/*
 * State of the table at g_shots +0x40, empty functions and a table setup around 0x10025000..0x1002e000.
 */
#ifndef HG_SIM_UNSORTED_1002_W2I_H
#define HG_SIM_UNSORTED_1002_W2I_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif
/* Zeroes the dwords at +0, 4, 8, 0xc, 0x10, 0x14, 0x18, 0x1c, 0x20 of entry `index` of the 0x30-byte table at g_debris. */
void __cdecl Debris_Clear(int index);        /* returns 0 */

#endif
