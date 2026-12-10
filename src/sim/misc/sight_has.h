#ifndef HG_SIM_MISC_SIGHT_HAS_H
#define HG_SIM_MISC_SIGHT_HAS_H

#include "../util/access.h"
#include <stdint.h>
#include "../ai/sight_has.h"

/*
 * Whether unit has a clear shot at target: Vec_ToAngles(target z - unit z, g_w24AimDy, g_w24AimDz) for the yaw and
 * the range, a = fmod(target[0x68] + target[0x74] - yaw + f[g_sight360], 360); with check set and
 * f[g_sight90] < a < f[g_sight270] returns 0. Builds the segment of target (Weapon_MuzzleRay, cut to the range by
 * Segment_PointAt) and looks for a hit (Collide_SegmentCells, else Unit_FindNearby with target[4]): no hit gives whether target's
 * [0xf0] is unit's id | 0x200; a hit node with bit 0x100 in word +2 (or bit 0x200 with bit 0x400 in the id) gives
 * whether its word +0x24 is the id's low byte; otherwise 0.
 */
int __cdecl Sight_HasClearShot(UnitPtr target, UnitPtr unit, int check);

#endif
