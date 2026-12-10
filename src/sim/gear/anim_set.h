#ifndef HG_SIM_GEAR_ANIM_SET_H
#define HG_SIM_GEAR_ANIM_SET_H
#include <stdint.h>
#include "../gfx/resource_load.h"
#include "../libm/hg_math.h"
#include "../util/access.h"

/*
 * Sets the kind flags (0x1000..0x5000) of obj+0x90 from its type obj[0] and name; returns the flag set or 0; 0 when
 * obj+0x28 is NULL. (1.2 returned obj itself there, the pointer still in eax. Anim_SetupNonFoot and Gear_InitEntry OR
 * the result into +0x8c, but neither reaches that path: the first reads obj+0x28 before the call, the second runs
 * from Gear_Respawn with the unit of a non-NULL gear record.)
 */
uint32_t __cdecl Anim_SetKindFlags(UnitPtr obj);

#endif
