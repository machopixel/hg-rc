/*
 * A unit's weapon-state reset at respawn and the joystick profile name.
 */
#ifndef HG_SIM_UNSORTED_1005_W9B_H
#define HG_SIM_UNSORTED_1005_W9B_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Clears the dwords +0x8c, +0x90, +0x94 of the unit entry, sets bit 0x10 of +0x88, puts -1 into
 * 0x109b8b60[entry+4] and ors Anim_SetKindFlags(entry) into +0x8c. Returns the entry (what the original leaves in eax).
 */
UnitPtr __cdecl Gear_InitEntry(UnitPtr entry);

#endif
