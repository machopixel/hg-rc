#ifndef HG_SIM_AI_UNIT_BUILD_H
#define HG_SIM_AI_UNIT_BUILD_H

#include "../util/access.h"
#include <stdint.h>
#include "../hud/hud_draw_9.h"
#include "../libm/hg_math.h"

/*
 * Box of the object's node tree (block +0x48) at the origin, widened by the float at 0x1012b6a0 into obj+0x284..
 * +0x298, then the node is put back at the object's position (+0x58..) and angles (+0x64..).
 */
void __cdecl Unit_BuildBox(UnitPtr obj);

#endif
