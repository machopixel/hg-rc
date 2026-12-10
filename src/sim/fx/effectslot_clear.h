#ifndef HG_SIM_FX_EFFECTSLOT_CLEAR_H
#define HG_SIM_FX_EFFECTSLOT_CLEAR_H
#include <stdint.h>
#include "../util/hudobj_init.h"

/* Clears the fields +4, +8, +0xc, +0x10, +0x14, +0x18, +0x20 of record `index` of the 0x2c-byte table at g_effectSlots. */
void __cdecl EffectSlot_Clear(int index);

#endif
