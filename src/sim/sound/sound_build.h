#ifndef HG_SIM_SOUND_SOUND_BUILD_H
#define HG_SIM_SOUND_SOUND_BUILD_H
#include <stdint.h>
#include "../ai/hudobj_fill.h"

/*
 * Fills the 0x4b0 records of 8 bytes at 0x109f1520 with 0xFF and then, for each of the
 * 0x2c entries of 8 bytes at 0x10132248 whose short +0 is in 1..0x4af, stores the
 * shorts +2, +4, +6 of the entry in the shorts +0, +2, +4 of record number +0 and 0 in +6.
 */
void __cdecl Sound_BuildNameTable(void);

#endif
