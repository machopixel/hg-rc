#ifndef HG_SIM_GEAR_GEAR_RESET_H
#define HG_SIM_GEAR_GEAR_RESET_H

#include "../util/access.h"
#include <stdint.h>
#include "../weapon/damage_part.h"

/* Resets obj's unit for a (re)start (record = obj+0x28, unit = record[0]): another player's unit leaves its slot
 * (Gear_SaveSpawnTree; the own unit rebuilds the cockpit, Cockpit_Setup), the radius +0x53c from the model, the seven
 * interpolators of the record restarted (Ramp_Start; rates by owner and kind), the record's state cleared, the node
 * placed and read back (Node_MoveLocal / Node_Update / Node_WorldPoint / Node_GetPosition), the box of a kind-10 object
 * (Obj_Bounds) or a kind-4 object's model check (Unit_BuildBox) into +0x29c, the ground height +0x7c (Cell_TestPoint),
 * +0x154 (Attach_Add), the controls, Anim_SetupNonFoot, Node_RelinkCellsTree, the start throttle of a demo, Unit_SetupAfterLoad (a network
 * kind-3 unit as the own player's) and record+0x4d4 / [0x1013abc4]. */
void __cdecl Gear_Reset(UnitPtr obj);

#endif
