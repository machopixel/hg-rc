#ifndef HG_SIM_WEAPON_WEAPON_RANGE_H
#define HG_SIM_WEAPON_WEAPON_RANGE_H

#include "../util/access.h"
#include <stdint.h>
#include "../hud/weapon_range.h"

/*
 * The original leaves the result in st(0): the integer at obj+0xb4 as a double.
 */
double __cdecl Weapon_RangeOfSlot(UnitPtr obj);

#endif
