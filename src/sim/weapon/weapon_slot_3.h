#ifndef HG_SIM_WEAPON_WEAPON_SLOT_3_H
#define HG_SIM_WEAPON_WEAPON_SLOT_3_H
#include "../util/access.h"
#include <stdint.h>
#include "../util/util.h"

/* ---- lookups in global tables (util/lookup.c) ---- */

/* 0 when obj is null. Otherwise entry `index` of the 0x128-byte array at
 * *(obj+0x84) holds an index (+4) into the 0xd6-byte records at g_weaponDefs;
 * returns 1 when the dword at +0x86 of that record has any bit of `mask`. */
int __cdecl Weapon_SlotHasFlags(GearPtr obj, int index, unsigned mask);

/* obj has a count at +0x4f8 and a 0x128-byte array at +0x84. Returns 1 when
 * the count is non-zero and no entry has both +8 != -1 and +0x20 != 0.
 * obj must not be null (the original reads +0x4f8 regardless). */
int __cdecl Weapon_AnyReady(struct GearBlock *obj);

#endif
