#ifndef HG_SIM_GEAR_GEAR_COUNT_H
#define HG_SIM_GEAR_GEAR_COUNT_H
#include "../util/access.h"
#include <stdint.h>
#include "../menu/input_key.h"
#include <stddef.h>

/*
 * For i in 0..16 with d = dword 0x10138d70[i] and k = dword obj+0xbdb: count =
 * dword at 0x10138fe8 + k * 0x24c + 4 * d is stored at obj+0xb67+4*i, and the
 * first count dwords of 0x10138db8 + k * 0x24c + 0x50 * d are copied to
 * obj+0x617 + 0x50 * i.
 */
void __cdecl Gear_CountParts(GearPtr obj);

/* 8 gives 7, 9-10 give 3, 11-12 give 4, 13-16 give 2, anything else 0. */
int __cdecl Gear_PartGroup(unsigned kind);

#endif
