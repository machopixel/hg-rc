#ifndef HG_SIM_MISC_FLASHTEXT_START_H
#define HG_SIM_MISC_FLASHTEXT_START_H
#include "../util/access.h"
#include <stdint.h>
#include "../gear/flashtext_start.h"

/*
 * Starts the flashing text (0x101658c0.. : 0x389 ticks, counter 0, period 0x5a, 0x389 / 0x5a flashes, the text
 * number, visible) when [0x10179ce0] is set, copying the text of `which` into 0x101658d8: 0 .. 4 and 0xa, 0x14,
 * 0x15 pick one of the pointers [0x101c4eb0], [0x101c4e7c], [0x101c4e94], [0x101c4e58], [0x101c4e64],
 * [0x101c4e40], [0x101c4e48], [0x101c4560]; any other number the empty text at 0x10176958.
 */
void __cdecl FlashText_Start(uint32_t which);

/*
 * Records the death of the unit whose block is `block` (its player entry at block[0]) killed by player `killer`
 * (-2 for "left the game", -1 nobody): counts it in the 0x101653xx / 0x101654xx / 0x101655xx tallies (per team of
 * Unit_SideOf, per unit class block+0xbdb, for the two team slots of Unit_FindBySlot(1) / (2)), updates the score
 * [0x10179cac] and the ratings table 0x1016552c (Net_SendKills), starts the matching sound (Radio_SendOrder) for
 * own kills, marks the entry dead (bits 2 and 4 of +0x1c, block mode 4), announces a new group leader
 * (Hud_ShowMessage, Group_ForEachMember, Debug_FileText) and releases the unit (Unit_ResetAi, Gear_SetLod, Attach_Unlink).
 * Nothing when the own, replaying ([0x1017b8c4] byte 1) unit dies in a mode other than 7.
 */
void __cdecl Score_RecordKill(int killer, GearPtr block);

#endif
