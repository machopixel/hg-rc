#ifndef HG_SIM_FX_EFFECTSLOT_TICK_H
#define HG_SIM_FX_EFFECTSLOT_TICK_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../weapon/shot_add.h"

/* Per-tick update of the 0x100 entries of 0x2c bytes at g_effectSlots (see the code). */
void __cdecl EffectSlot_TickAll(void);

#endif
