/*
 * Functions around 0x10037670..0x1003db30.
 */
#ifndef HG_SIM_UNSORTED_1003_W2L_H
#define HG_SIM_UNSORTED_1003_W2L_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Finds the first of the [0x1015ea80] 0x7e-byte records at 0x109b9e20 whose dword +0x60 is `key`: releases each
 * non-zero object pointer in its four dwords from +0x50 with Obj_Delete and clears them, sets dword +4 to -1 and
 * the short +0x7c to 1.
 */
void __cdecl Slot_DeleteObjects(const void *key);

#endif
