#ifndef HG_SIM_WORLD_PART_NEAR_H
#define HG_SIM_WORLD_PART_NEAR_H
#include <stdint.h>
#include "../misc/menu_key.h"
#include "../util/access.h"


/*
 * id -1: returns 1 when an entry of the list at [0x109e3760] (next at +0x690) lies closer than 1000 to the position
 * (+0x70..0x78) of the object [*obj + 0x48]; otherwise returns 1 when an entry has +0x124 == id. Else 0.
 */
int __cdecl Part_NearUnit(GearPtr obj, int id);

#endif
