#ifndef HG_SIM_GEAR_ANIM_SETUP_2_H
#define HG_SIM_GEAR_ANIM_SETUP_2_H

#include "../util/access.h"
#include <stdint.h>

/*
 * Clears obj+0x94, sets obj+0x90 to the (unaligned) dword at +0x5ff of the block that obj+0x28 points to,
 * and calls the original 0x1004ee50(obj) when dword 0x1015f3a8 is 0.
 */
void __cdecl Anim_SetupUnit(UnitPtr obj);

#endif
