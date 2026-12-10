#ifndef HG_SIM_MISC_MISC_MOUNTS_H
#define HG_SIM_MISC_MISC_MOUNTS_H
#include "../util/access.h"
#include <stdint.h>
#include "../gear/gear_close_2.h"

/* ---- A deliberate fix of an original bug ---- The design loader 0x1005bb7a
 * gives a weapon slot the mount code 7 / 3 / 4 / 2 (Gear_PartGroup), but the part it sits on is the part code of its
 * kind, and 0x1006bf33 searches for that part code: no slot of such a design is ever switched off when its part is
 * destroyed. Sim_NoteWeaponMount (from Gear_BuildFromDesign) records the slot's part, Sim_ForgetWeaponMount (from
 * Gear_BuildDesign, whose codes match) drops a stale record, and Gear_CloseWeapon switches off the recorded slot of
 * the destroyed part when its own search finds none. The table lives on the C side only.
 */
void __cdecl Sim_NoteWeaponMount(GearPtr gear, WSlotPtr slot, int32_t part);

void __cdecl Sim_ForgetWeaponMount(WSlotPtr slot);

/* the recorded slot of gear's part, while it still holds the same weapon; else null */
WSlotPtr __cdecl Sim_FindWeaponMount(GearPtr gear, int32_t part);

#endif
