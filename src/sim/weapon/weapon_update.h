#ifndef HG_SIM_WEAPON_WEAPON_UPDATE_H
#define HG_SIM_WEAPON_WEAPON_UPDATE_H

#include "../util/access.h"
#include <stdint.h>
#include "../crt/hg_winheap.h"
#include "../files/crt_f.h"
#include "../fx/palette_load.h"

/* ---- weapon/weapon_update.c ---- */
/*
 * Refreshes the two dwords +0xbc / +0xac of the object with Value_MoveLinear around a test of the segment
 * Weapon_MuzzleRay gives: when Collide_SegmentCells finds something with flag 0x100 or 0x200 in its word +2, +0xc4 gets the
 * segment's length (Segment_Length, truncated; 2000 when not above [0x1012bd38]) and, for the current unit, the
 * find goes to [0x1017e678]. +0xb0 = +0xc4. Returns the find (or 0).
 */
MdlPtr __cdecl Weapon_UpdateRange(UnitPtr obj);

#endif
