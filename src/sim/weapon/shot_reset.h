#ifndef HG_SIM_WEAPON_SHOT_RESET_H
#define HG_SIM_WEAPON_SHOT_RESET_H
#include <stdint.h>
#include "../util/hudobj_init.h"

/*
 * Resets the 0x200 records of 0x156 bytes at g_shots (dword +0 = -1, +0x3c = 0, then
 * Shot_Reset) and the 0x100 records of 0x2c bytes at g_effectSlots (see the code for
 * the fields, then EffectSlot_Clear), zeroes six counters at 0x1015dbd8..0x1015dbf0 and the
 * 0x1d4 bytes at 0x101653e0.
 */
void __cdecl Shot_ResetAll(void);

/* Resets record `index` of the 0x156-byte table at g_shots to its initial values. */
void __cdecl Shot_Reset(int index);

#endif
