#ifndef HG_SIM_AI_UNIT_SET_8_H
#define HG_SIM_AI_UNIT_SET_8_H
#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../util/vec_normalise.h"

/*
 * Unless the dword obj + 0x50c is 1: the float at [obj + 0] + 0x110 = fmod(fmod(f1 + f2, 360.0) + 360.0, 360.0)
 * with f1 the float at [obj + 0] + 0x68 and f2 the float at obj + 0xc.
 */
void __cdecl Unit_SetTurretAim(GearPtr obj);

#endif
