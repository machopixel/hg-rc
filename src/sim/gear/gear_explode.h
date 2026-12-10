#ifndef HG_SIM_GEAR_GEAR_EXPLODE_H
#define HG_SIM_GEAR_GEAR_EXPLODE_H
#include <stdint.h>
#include "../util/access.h"
#include "../weapon/gear_explode.h"

/*
 * obj[0] is the object (position at +0x58..0x60, number at +0x150). When obj+0x4d8 is 0 calls 0x10024616(number,
 * 0x24, position, position); otherwise, when 0x1009c929(100) <= 20, moves x and z by half of a value of 0x1009c969
 * each and calls 0x10024616 with 0x3e (when 0x1009c929(100) < 60) or 0x10b.
 */
void __cdecl Gear_Explode(GearPtr obj);

/* For the slots obj+0x4a8 and +0x4ac that are set: stores the slot in [obj[0]]+0x50 and calls 0x10024684 and 0x100a9cfb. */
void __cdecl Gear_UpdateHardpoints(GearPtr obj);

/*
 * Calls 0x10061f8e(0, -value, 0) when obj[0]+4 is the current entry [0x1017b8c8], then 0x1000ed52 with the position
 * of obj[0] relative to the point at [0x1014cae0] (y also less obj+0x520) and the name "AFXHGCOO" (value > 140) or
 * "AFXHGJLR".
 */
void __cdecl Gear_OnHit(GearPtr obj, float value);

void __cdecl Gear_NetDamage(GearPtr obj);

#endif
