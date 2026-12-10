#ifndef HG_SIM_WEAPON_WEAPON_SELECTED_H
#define HG_SIM_WEAPON_WEAPON_SELECTED_H
#include "../util/access.h"
#include <stdint.h>
#include "../mission/weapon_selected.h"

/*
 * With e = obj[0x84] + 0x128 * (signed dword obj+0x4fc) (0 returned when that dword
 * is -1): when the signed dword at g_weaponDefs +0x2c + 0xd6 * e[4] and e[0x20] are both
 * positive, clears e[0x20], sets e[8] to -1 and returns 1; otherwise returns 0.
 */
int __cdecl Weapon_SelectedAmmo(GearPtr obj);

#endif
