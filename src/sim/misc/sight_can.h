#ifndef HG_SIM_MISC_SIGHT_CAN_H
#define HG_SIM_MISC_SIGHT_CAN_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../sound/mono_show.h"

/*
 * Whether obj can see its target: a = fmod(obj[0x68] + obj[0x74] - obj[0xe8] + f[g_sight360], 360) (floats);
 * with check set and f[g_sight90] < a < f[g_sight270] returns 0. Builds the segment of obj (Weapon_MuzzleRay, cut to
 * obj[0xd8] by Segment_PointAt) and looks for a hit (Collide_SegmentCells, else Unit_FindNearby with id obj[4]): no hit gives
 * 1; a hit node with bit 0x100 (or 0x200) in word +2 and bit 0x200 (or 0x400) in obj[0xf0] gives whether its word
 * +0x24 equals the low byte of obj[0xf0]; otherwise 0.
 */
int __cdecl Sight_CanSeeTarget(UnitPtr obj, int check);

#endif
