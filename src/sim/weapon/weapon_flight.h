#ifndef HG_SIM_WEAPON_WEAPON_FLIGHT_H
#define HG_SIM_WEAPON_WEAPON_FLIGHT_H

#include "../util/access.h"
#include <stdint.h>
#include "../ai/ai_state_2.h"
#include "../files/crt_f.h"
#include "../hud/hud_draw.h"
#include "../libm/hg_math.h"

/* Flight time (st(0)) of weapon wpn fired from obj: obj+0x50 becomes the node of the record obj+0x28 picked by
 * wpn+0x11c (dword +0x498 + 4 * it); 0.0 when obj or that node is 0. Otherwise with the unit aim direction
 * (Weapon_MuzzleSegment + Vec_NormaliseTable), the muzzle speed s = float +0x3c of the weapon kind wpn+4 (0xd6-byte records at
 * g_weaponDefs), g = -[0x1013abc0] * (int +0x38) * 0.5, the height h = node.y - obj+0x7c and v = s * dir.y:
 * t = (-v - sqrt(v * v - 4 g h)) / (2 g), or (-v + sqrt(...)) / (2 g) when that is negative. */
float __cdecl Weapon_FlightTime(UnitPtr obj, WSlotPtr wpn);

#endif
