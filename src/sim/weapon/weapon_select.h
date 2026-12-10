#ifndef HG_SIM_WEAPON_WEAPON_SELECT_H
#define HG_SIM_WEAPON_WEAPON_SELECT_H
#include "../util/access.h"
#include <stdint.h>
#include "../ai/weapon_select.h"

/*
 * obj+0x84 points to 0x128-byte records (+0: id or -1, +4: index into the
 * 0xd6-byte table at g_weaponDefs, +8, +0xc), obj+0x4f8 is a count and obj+0x4fc
 * the number of the current record. Returns 0 when v is not in 0..2 or the
 * count is not positive; 1 when the current record already has +0xc == v;
 * otherwise looks for the first of the 8 records with a non-negative +4,
 * +0 != -1, +0xc == v, +8 != -1 and the bit with value 4 in the dword +8 of its table entry
 * set, makes it current (obj+0x4fc) and returns 1, else 0.
 */
int __cdecl Weapon_SelectGroup(GearPtr obj, int v);

/* -1 when obj+0x4fc is -1, else 1 if the dword +8 of the current record (obj+0x84 + 0x128 * obj+0x4fc) is 1, else 0. */
int __cdecl Weapon_SelectedReady(struct GearBlock *obj);

#endif
