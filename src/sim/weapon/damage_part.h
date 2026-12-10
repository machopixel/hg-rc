/*
 * Game functions of HGSIM.DLL around 0x10060000..0x1006ffff.
 */
#ifndef HG_SIM_UNSORTED_1006_W10_H
#define HG_SIM_UNSORTED_1006_W10_H

#include "../data/shots.h"
#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Destroys part (1..16) of the damage block b (unit = b[0], parts at +0x88, 0x3c bytes, flag 0x2000 of +0x36): the part
 * is cleared and marked, then hidden on the unit's node (Node_LaunchKey, or Node_RemoveKey for a soft hit or a kind-9
 * unit). Part 1 of a kind-1/9 unit scores the kill (Score_RecordKill) where it counts, else the part comes back; parts
 * 2 and 7 take parts 3, 4 and 1 with them and throw debris (Fx_NewDebris at the points +0x4c0 / +0x4c4); parts 5 and 6
 * cripple the unit (+0x560 bit 0x20, a fall direction +0xc19 / +0x562, +0x570, Radio_SendOrder for the own unit). The
 * last part kills the unit unless it is flagged or already down (+0x4f0 4 or 5). */
void __cdecl Damage_PartDestroyed(int32_t killer, GearPtr b, int32_t part, int32_t flag);

/* A hit on system cell k of part part of the damage block b (codes at +0x617 + part * 0x50, k words; only for kind-1 units):
 * the code (0x1b8a..0x2328) breaks a system - the cockpit message for the own unit (Radio_SendOrder), the system's state
 * fields of b (+0xbab..+0xc4d, the throttle factor +0x500, the repair timer +0xc39) - an empty cell passes the hit on
 * to the next one (up to +0xb67 + part * 4), 0x1b8a destroys the part (Gear_OnPartEvent); the cell is cleared. */
void __cdecl Damage_PartHit(int32_t killer, GearPtr b, int32_t part, int32_t k, int32_t flag);

/* A shot hits part (1..17) of the damage block b: armour +0 and structure +8 of the part (0x3c bytes at +0x88) take the
 * shot's damage (+0x70 less the armour, times +0x74; kinds +0x7c 1..4 split it; a shot that does not pierce takes +0x78
 * off the armour), with sparks (Fx_NewBurst) and the hit sound; a structure hit destroys the part at 0 (Gear_OnPartEvent)
 * or hits two systems (Damage_PartHit), and the part's damage level goes to the node (Node_SetLevel). */
void __cdecl Damage_Apply(int32_t killer, GearPtr b, int32_t flag, ShotRecord *shot, int32_t part);

#endif
