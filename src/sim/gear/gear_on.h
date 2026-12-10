#ifndef HG_SIM_GEAR_GEAR_ON_H
#define HG_SIM_GEAR_GEAR_ON_H
#include "../util/access.h"
#include <stdint.h>
#include "../hud/hud_draw_9.h"
#include "../libm/hg_math.h"

/*
 * Event `code` (with the 16-bit value a) for the record s: removes the object's child (Part_FindHardpoint) for codes 2
 * and 3 (3 also Gear_CloseJumpJets and s+0xc45 = 1), passes codes 9, 10, 11, 13..16 to 0x1006bf33, and for an object of
 * type 9 sets flags and plays the sound "AFXINFD" + one of three digits (Sound_PlayAtPoint50B) at its position relative
 * to the camera; other types go to 0x1006ad98.
 */
void __cdecl Gear_OnPartEvent(uint32_t a, GearPtr s, int32_t code);

#endif
