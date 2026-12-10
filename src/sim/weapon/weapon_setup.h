#ifndef HG_SIM_WEAPON_WEAPON_SETUP_H
#define HG_SIM_WEAPON_WEAPON_SETUP_H

#include "../util/access.h"
#include <stdint.h>
#include "../ai/ai_state_2.h"
#include "../files/crt_f.h"
#include "../libm/hg_math.h"

/*
 * Sets obj+0x50 from the block (+0x28) record table; [0x1012bc2c] when it is 0 (or kind is not 0x200 and
 * Target_OfCurrent gives nothing). Takes the height h (entity `who` +0x5c for kind 0x200, else the second value of
 * Node_GetPosition of that object), the direction of Weapon_MuzzleSegment (Vec_NormaliseTable), the type's float +0x3c (0x45 in its
 * +0x10 adds the double [0x1012bc00] to y) and g = -[0x1013abc0] * type+0x38 * [0x1012bbf8]; solves
 * t = (-vy - sqrt(vy*vy - [0x1012bbf4]*g*(y - h))) / ([0x1012bc30]*g) (the other root when that is negative)
 * with y from Node_GetPosition of obj+0x50, hands (vx, vy, vz) * t to Vec_ToAngles and returns its second answer
 * / [0x1012bc20] as a double in st(0).
 */
double __cdecl Weapon_SetupAim(UnitPtr obj, int kind, int who);

#endif
