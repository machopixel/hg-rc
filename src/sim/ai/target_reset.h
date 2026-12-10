#ifndef HG_SIM_AI_TARGET_RESET_H
#define HG_SIM_AI_TARGET_RESET_H
#include <stdint.h>
#include "../hud/hudobj_set_2.h"

/* Resets record `index` of the table of 0x50-byte records at 0x109e9ba0 (words at +0 and +6 = 0, +8 = -1, dwords +0xc and +0x10 = 0, byte +0x18 = 0, dword +0x4c = 0x80000000). */
void __cdecl Target_Reset(int index);

/* Target_Reset(i) for i = 0..253. */
void __cdecl Target_ResetAll(void);

#endif
