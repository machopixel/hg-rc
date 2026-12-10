/*
 * Leaf functions of HGSIM.DLL from 0x100d1a60..0x100da428.
 */
#ifndef HG_SIM_W2G_100D_H
#define HG_SIM_W2G_100D_H
#include "../util/access.h"
#include "../menu/weapon_set.h"

#include <stdint.h>
#include "../render/palette_busy.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * The table of 0x128-byte entries at obj[0x84]: when 0 <= value < 3 (signed)
 * sets the dword at +0xc of entry `index` to value.
 */
void __cdecl Weapon_SetGroup(GearPtr obj, int index, int value);
/*
 * Toggles bit 0x4000 of the word at obj + 0x560. Then with n = obj[0x4fc]:
 * calls Weapon_SetGroup(obj, n + 1 (or 0 when that entry's first dword is -1),
 * value of entry n's +0xc), i.e. the value of entry n goes to the next entry (or entry 0).
 */
void __cdecl Weapon_ToggleLink(GearPtr obj);

/*
 * Copies (strcpy, Str_Copy) the 46 texts [0x101c4e38], [0x101c4dfc], ... [0x101c4edc] (the weapon
 * and ammunition names, e.g. [0x101c4b44] "LRP16", [0x101c4b74] "MRP18") into the 0xd6-byte name
 * records at g_weaponDefs +0x8a + 0xd6 * i, in the order of the original. Called by Text_InitStrings.
 */
void __cdecl Weapon_SetNames(void);

#endif
