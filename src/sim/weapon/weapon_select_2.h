#ifndef HG_SIM_WEAPON_WEAPON_SELECT_2_H
#define HG_SIM_WEAPON_WEAPON_SELECT_2_H
#include "../util/access.h"
#include <stdint.h>
#include "../ai/weapon_select_2.h"

/* ---- weapon/weapon_select_2.c ---- */
/*
 * A block has a count at +0x4f8 (the functions do nothing for 0 or less), a
 * selected record number at +0x4fc and a pointer at +0x84 to 8 records of 0x128
 * bytes. A record has dwords at +0 (-1 = unused), +4 (index into the 0xd6-byte
 * table at g_weaponDefs, negative = none), +8 (-1 = none) and +0xc (compared
 * between records). Bit 2 of the table entry's dword at +8 gates a record.
 */
/* For each i < 8 with a flag set in the dwords at 0x101853c0 (cleared here): sets the record's +8 to 2, +0x2c from its table entry, +0x10 to 0 and +0x18/+0x1c. */
void __cdecl Weapon_ApplySelection(GearPtr block);

/* Looks round the other 7 record numbers after the selected one for a record with the same +0xc and a gate bit; selects it, else calls Weapon_SelectNextInGroup when flag is non-zero. */
void __cdecl Weapon_SelectNext(GearPtr block, int flag);

/* Advances the selected record number (mod 8) until its record is in use, has a table entry and passes the gate; ends early on [0x10179ccc] with [[block]+4] == [0x1017b8c8]. */
void __cdecl Weapon_Cycle(GearPtr block);

/* Starting with the +0xc value after the selected record's, finds the first i whose record has that +0xc value and the gate bit, and selects it. */
void __cdecl Weapon_SelectNextInGroup(GearPtr block);

/* Weapon_SelectNextInGroup of the block (dword +0x28) of the table 0x109e8b40 entry [0x1017b8c8]. */
void __cdecl Weapon_SelectNextOwn(void);

#endif
