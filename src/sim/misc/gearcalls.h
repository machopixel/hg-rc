#ifndef HG_SIM_MISC_GEARCALLS_H
#define HG_SIM_MISC_GEARCALLS_H
#include "../util/access.h"
#include <stdint.h>
#include "../ai/gearcalls.h"
#include "../routines.h"

/* The set-up routine `routine` (a number) of a new gear: routine(index, gear). */
void __cdecl Gear_Init(GearInitRt routine, int index, UnitPtr gear);

/* The gear method `routine` (a number, from the gear object +0x30..+0x44) on arg. */
void __cdecl Gear_Method(GearMethodRt routine, void *arg);

#endif
