/* The weapon kinds' table itself. Only for the weapons module (data/weapons.c, weapon/weapon_set.c, which writes the
   kinds' names at load) and the data reset; every other file asks Weapon_Get (data/weapons.h). */
#ifndef HG_SIM_DATA_WEAPONS_TABLE_H
#define HG_SIM_DATA_WEAPONS_TABLE_H

#include "weapons.h"

extern WeaponDef g_weaponDefs[WEAPON_KINDS];

#endif
