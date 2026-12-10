#ifndef HG_SIM_GEAR_GEAR_BREAK_H
#define HG_SIM_GEAR_GEAR_BREAK_H
#include "../util/access.h"
#include <stdint.h>
#include "../hud/hud_draw_9.h"
#include "../libm/hg_math.h"

/*
 * For the record s (+0 object): steps through the entries of the table at 0x109a8650 (0x54 bytes) with
 * Target_Step while s+0x50c is 1, marks them, plays the sound g_soundAfxhdsat for a newly marked entry, then
 * (unless the state was ended) runs 0x100c2ae5 / Nav_KeepOrDrop / Ai_HeadingSpeed and keeps the dword +0x218 of the
 * object in step with the +8 of its block +0x54.
 */
void __cdecl Gear_NavMarks(GearPtr s);

#endif
