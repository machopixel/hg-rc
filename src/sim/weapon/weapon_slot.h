#ifndef HG_SIM_WEAPON_WEAPON_SLOT_H
#define HG_SIM_WEAPON_WEAPON_SLOT_H
#include <stdint.h>
#include "../world/model_get.h"

struct GearBlock;
/*
 * 1 when entry `index` of the 0x128-byte array at *(obj+0x84) points (by its dword +4) to a record of the
 * 0xd6-byte table at g_weaponDefs whose dword +0x10 is 0x3d, 0x42 or 0x43; 0 otherwise and for a NULL obj.
 */
int __cdecl Weapon_SlotIsMissile(const struct GearBlock *obj, int index);

#endif
