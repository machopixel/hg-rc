#ifndef HG_SIM_AI_CONTROL_CLEAR_H
#define HG_SIM_AI_CONTROL_CLEAR_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../render/archive_item.h"

/*
 * Resets the control record +0x28 of obj (nothing when there is none). The record's +0 is its unit, whose +0x48
 * is its scene node and +0x54 its state block. 0x1002bca0 when the unit (+4) is the player's (0x1017b8c8); +0x53c
 * takes the word +0x6c of the node's object; the two timers +4 and +0x14 restart with 0.2 (Ramp_Start); the
 * words +0x4fc, +0x4e8, +0x508, +0x4f4, +0x4f0, +0x4d8, +0x4e0, +0x504, +0x50c, +0x54c, +0x544 are cleared and
 * the flags word +0x560 becomes 0x2000. The node is moved by (0, float +0x520, 0) (Node_MoveLocal), updated
 * (Node_Update), its orientation set from the unit's +0x64..+0x6c (Node_WorldPoint) and its position copied to
 * the unit's +0x58..+0x60 (Node_GetPosition). The unit's +0x94 and +0x90 are cleared, +0x154 = Attach_Add(1,
 * unit), Node_RelinkCellsTree(node); in the state block +0x46 and +0x31 (bytes) and +8 are cleared; then 0x10011093(unit)
 * and +0x4d4 = 0.
 */
void __cdecl Control_Clear(UnitPtr obj);

/*
 * One step of a control record (unit at +0): 0x10011681(unit). In state 2 (+0x4f0): 0x100d4590(record); the
 * unit's target word +0xf0 is dropped for a unit of kind (+0x14) 2, for kind 3 of the player (+0xc ==
 * 0x1017b8c8), and when it has no 0x1000 bit and 0x100cb4fb(unit) answers 0; 0x100d6833(record); +0x50c and the
 * state block's byte +0x46 cleared, its +8 too when the flags word +0x560 has 4 and not 8. With the float +0x534
 * at least 360 the heading (state block +4) is taken: +0xc moves to heading - (heading - +0xc brought into
 * -180..180 by steps of 360) and +8 = heading; otherwise +8 is limited to -+0x534..+0x534. +0x18 = state block
 * +0. In the other states +8, +0x18 and the state block's +8, +4, +0 are cleared. Then the state moves on:
 * 0 -> 1 with the time +0x4d8 = now (0x1015dc78) + 0x43e + Rand_Mod(0x16a); 1 -> 2 once now passes +0x4d8;
 * 3 -> 0; in 4 +0x4d8 is set to now + 0x712 (Gear_EjectNotify) when it is 0 and Gear_Explode(record) runs while
 * now is before it.
 */
void __cdecl Control_Step(GearPtr ctl);

#endif
