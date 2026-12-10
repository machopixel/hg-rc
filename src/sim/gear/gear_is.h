#ifndef HG_SIM_GEAR_GEAR_IS_H
#define HG_SIM_GEAR_GEAR_IS_H

#include "../util/access.h"
#include <stdint.h>
#include "../ai/unit_can.h"

/*
 * 1.2's replacement (1.2 0x10010cd2): may the unit act this tick? 1 for any unit that is not a gear (+0 1 or 9)
 * driven here (+0x14 2, or 3 with +0xc the player); for those 0 while its jets are cut (unit +0x560 bit 0x20) or it
 * is busy (+0x562 & 0x60e), and then, busy with bit 8 and the jets not cut, control byte +0x55 = 1. The tests
 * 0x10010bb4 (busy), 0x10010bf4 (jets cut), 0x10010c72 (bit 8) and the setter 0x10010cb0 are 1.2's own functions.
 */
int __cdecl Gear_IsBusy(UnitPtr obj);

int __cdecl Gear_JetsCut(UnitPtr obj, int unused);

int __cdecl Gear_HasBit8(UnitPtr obj);

void __cdecl Gear_SetJetControl(UnitPtr obj);

int __cdecl Gear_JetCheck(UnitPtr obj);

#endif
