#ifndef HG_SIM_WEAPON_WEAPON_MUZZLE_2_H
#define HG_SIM_WEAPON_WEAPON_MUZZLE_2_H

#include "../util/access.h"
#include <stdint.h>
#include "../fx/fx_move.h"

/*
 * *a = 0, *b = 0, *c = 1.0f; reads three floats p, q, r with Node_WorldPoint(obj[0x4c], ...). With s = obj[0x28]:
 * when bit 4 or 0x400 of the word s[0x562] is set, p += s[0x1c]; else p = s[0x1c]. In both cases, when the
 * dword [s[0]] is 1 or 9, q += s[0xc] / 4.0f. Builds a matrix with Mat_FromAngles(m, p, q, r, 0, 0, 0) and turns
 * (*a, *b, *c) with it (Mat3_MulVec).
 */
void __cdecl Weapon_MuzzleDirection(UnitPtr obj, float *a, float *b, float *c);

/*
 * With s = obj[0x28] and e = s[0x84] + 0x128 * s[0x4fc]: reads three dwords with Weapon_TargetPoint(obj, .., e), copies
 * Node_WorldMatrix(s[0x498 + 4 * e[0x11c]]) to dst with 0x100a9e1a and stores the three dwords with Node_SetLocalPosition.
 */
void __cdecl Weapon_MuzzleMatrix(UnitPtr obj, void *dst);

#endif
