#ifndef HG_SIM_GEAR_GEAR_RESPAWN_H
#define HG_SIM_GEAR_GEAR_RESPAWN_H
#include <stdint.h>
#include "../net/gear_respawn.h"

/*
 * (Re)spawns the gear of group index (0..0x18, its record 0x109e8b40[index] +0x28), unless force is 0 and the group's
 * word +0x1c lacks bit 1: the record's motion and the control block +0x54 cleared, +0x520 = +0x588, the model rebuilt
 * from its design (Gear_LoadDesign of the name +0xbeb, Node_FindKey, Gear_LinkControlHeaders, Gear_BuildDesign; [0x1014c99c] = index
 * meanwhile), the node refreshed, the unit flags reset (word +0x1c & 0xbff8 | 0x10), Objective_ResetMap in a network game,
 * Gear_InitEntry and Gear_Reset. A start point is drawn from the unit's start zone (0x109b8420 + side * 0x74:
 * Rand_Mod of its count, never the last one +0x280, and the next one while another group stands on it, moved by
 * the side's matrix g_groups[].matrix with Mat3x4_TransformPoint), the node placed there on the ground (Cell_TestPoint, less
 * the lower of the two feet nodes +0x4c0 / +0x4c4), and the player's view state reset (Cockpit_DrawAll). Returns 1, or 0
 * when there is nothing to spawn.
 */
int __cdecl Gear_Respawn(int32_t index, int32_t force, uint32_t unused3, uint32_t unused4);

#endif
