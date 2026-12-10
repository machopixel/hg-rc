#ifndef HG_SIM_GEAR_GEAR_SET_H
#define HG_SIM_GEAR_GEAR_SET_H
#include <stdint.h>
#include "../misc/plugin_load.h"
#include <stdarg.h>

/* (unit index, level slot 0..3; -1 does nothing): switches every 0x7e-byte entry of the unit to that slot
 * (0x1003aecb, or the list removals); 0 when one switch failed, else 1. */
int __cdecl Gear_SetLod(uint32_t unit, int slot);

#endif
