#ifndef HG_SIM_RENDER_SKY_SET_H
#define HG_SIM_RENDER_SKY_SET_H
#include <stdint.h>
#include "../net/sky_set.h"


/*
 * Table of 8-byte entries at 0x1013ab98 (dword, dword). Only when [0x1015ebb0] is 1 and index differs from
 * [0x1013abb8]: takes the entry's second dword (0xb5 when [0x109b9e08] is 1, which is cleared; 0x16a, and [0x1015eb98]
 * incremented, when [0x1015eb98] is 2), runs 0x100d3830(entry's first dword, that value) and stores index in
 * [0x1013abb8].
 */
void __cdecl Sky_SetPhase(int index);

#endif
