#ifndef HG_SIM_WEAPON_WEAPON_MUZZLE_H
#define HG_SIM_WEAPON_WEAPON_MUZZLE_H

#include "../util/access.h"
#include <stdint.h>
#include "../hud/weapon_muzzle.h"

/*
 * Floating point (x87 at the 53-bit precision the Windows loader sets: intermediates are doubles, stored results floats).
 * Gets three floats a, b, c from 0x100d6f92(obj) and three (d, e, f) from Node_GetPosition(the pointer at obj+0x4c), adds the float that
 * [0x1015ef1c] points to (when set) to e, and calls Segment_Set(out, d, e, f, a, b, c, 150000.0f).
 */
struct Segment;
void __cdecl Weapon_MuzzleRay(UnitPtr obj, struct Segment *out);

/*
 * Builds the 0x44-byte block with Weapon_MuzzleRay, applies Segment_PointAt with the float of Weapon_RangeOfSlot(obj), gets three floats
 * from Weapon_TargetPoint(obj, ..., q) and stores block[3..5] minus those in *x, *y, *z.
 */
void __cdecl Weapon_MuzzleSegment(UnitPtr obj, float *x, float *y, float *z, WSlotPtr q);

#endif
