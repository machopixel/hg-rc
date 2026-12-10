#ifndef HG_SIM_WEAPON_WEAPON_SLOT_2_H
#define HG_SIM_WEAPON_WEAPON_SLOT_2_H
#include <stdint.h>
#include "../world/model_point.h"

struct GearBlock;
/* 1 when the dword at +0x10 of the 0xd6-byte table entry g_weaponDefs + 0xd6 * (record idx of obj+0x84 +4) equals val; obj is checked for null. */
int __cdecl Weapon_SlotKindIs(struct GearBlock *obj, int idx, int val);

#endif
