#ifndef HG_SIM_GEAR_GEAR_CLEAR_H
#define HG_SIM_GEAR_GEAR_CLEAR_H
#include <stdint.h>
#include "../ai/weapon_select_2.h"
#include "../net/gearword_pack.h"

/* Sets the 25 dwords from 0x109b8b60 to -1. */
void __cdecl Gear_ClearSlotsLast(void);

#endif
