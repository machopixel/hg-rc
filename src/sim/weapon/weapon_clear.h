#ifndef HG_SIM_WEAPON_WEAPON_CLEAR_H
#define HG_SIM_WEAPON_WEAPON_CLEAR_H
#include "../util/access.h"
#include <stdint.h>
#include "../gear/input_release.h"

/* Of the 0x128-byte records at obj+0x84, sets the dwords +4 and +8 of the one numbered by the dword obj+0x5fb to -1. */
void __cdecl Weapon_ClearSlot(GearPtr obj);

#endif
