/*
 * The entry table of slots.c (0x7e-byte entries at 0x109b9e20, count 0x1015ea80), the plugin probe by list file and a
 * row copy on the display record [0x1015e698].
 */
#ifndef HG_SIM_UNSORTED_1003_W9C_H
#define HG_SIM_UNSORTED_1003_W9C_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* ---- world/slot_clear.c ---- */
/*
 * The first entry whose dword +0x60 is `key` gets its four dwords +0x50..+0x5c cleared, +4 = -1 and the word
 * +0x7c = 0 (the twin of 0x1003b8e3, which also releases the four and sets the word to 1). Nothing otherwise.
 */
void __cdecl Slot_ClearKey(const void *key);

#endif
