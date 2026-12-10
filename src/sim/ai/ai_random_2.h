#ifndef HG_SIM_AI_AI_RANDOM_2_H
#define HG_SIM_AI_AI_RANDOM_2_H

#include "../util/access.h"
#include "../data/aikeys.h"
#include <stdint.h>
#include "../debug/fns.h"

/* 1 when the signed dword obj+0x514 is positive and Rand_Mod((0x14 - obj+0x514) * 2) returns 0. */
int __cdecl Ai_RandomFlee(struct GearBlock *obj);

/*
 * Returns an order key: -1 when obj+0 is 1, 0 when obj has no entry in the pointer table at 0x109e8b40, else 2 when
 * the entry's kind (+0) satisfies Unit_IsVehicleKind and obj's kind does not, 0 otherwise. The index is the low byte
 * of the word obj+0x1aa, used only if its bit 0x200 is set. (1.2 left leftovers above ax, obj's upper half among
 * them; its one caller, 0x100a6956, keeps only ax.)
 */
AiOrderKey __cdecl Ai_PartnerKey(UnitPtr obj);

#endif
