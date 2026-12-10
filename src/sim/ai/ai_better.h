/*
 * Functions of HGSIM.DLL in 0x1000xxxx.
 *
 * Shared layout (proved by the code below): an object has a pointer at +0x84 to 0x128-byte records,
 * their count at +0x4f8 and the number of the current record at +0x4fc
 * (-1 = none). A record's dword +4 is an index into the 0xd6-byte table at
 * g_weaponDefs (called "entry" below).
 */
#ifndef HG_SIM_UNSORTED_1000_W3T_H
#define HG_SIM_UNSORTED_1000_W3T_H


#include "../util/access.h"
#include "../data/weapons.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * 1 when the current record of obj (obj+0x4fc) passes: Weapon_InRange(*obj, entry)
 * is 1 or 2, Weapon_SelectedReady(obj) is 1, the dword at record+0x20 is not zero and
 * the int at obj+0x4dc is not above the int at 0x1015dc78. Then the optional
 * outputs receive the record number, its entry index (record+4), the entry
 * address and the record address. Returns 0 for a null obj, with no current
 * record, and (before looking at the record) when *obj is of kind 3 (dword
 * +0x14) and the owner it names in word +0x1aa (low byte, group 0x200 in the
 * next nibble) is another object that is of kind 0 or 1.
 */
int __cdecl Ai_PickReadyWeapon(GearPtr obj, int *record, int *entryIndex, const WeaponDef **entry, WSlotPtr *recordAddr);

/*
 * Walks the records of the object obj+0x28 (the owner) and marks (record+0xc
 * = 1) those whose entry gives Weapon_InRange(obj, entry) == 2 (and record+0x20
 * != 0, record+8 != -1), as long as the sum of the floats owner+0x4e8 and the
 * entries' +0x44 stays below the int obj+0x1e4 (not checked when obj+4 is the
 * player index 0x1017b8c8). Adds a bonus to the float obj+0x54 points to,
 * and selects the first marked record whose entry has bit 1 of entry+0x86 and
 * record+8 == 1 (else lets Weapon_SelectGroup pick one; when nothing is marked
 * Weapon_SelectNext runs). *flag is set to 1 when a record was selected. Returns
 * 1 when anything was marked.
 */
int __cdecl Ai_MarkWeapons(UnitPtr obj, int *flag);

/*
 * 1 when one of the `count` 0x128-byte records at recs, other than skip, has an
 * entry whose dword +0x78 is above (unsigned) that of the entry of skip and
 * Weapon_InRange(obj, entry) is 2. Stops at the first.
 */
int __cdecl Ai_BetterWeaponExists(UnitPtr obj, WSlotPtr recs, WSlotPtr skip, int count);

#endif
