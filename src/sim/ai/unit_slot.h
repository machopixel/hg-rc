#ifndef HG_SIM_AI_UNIT_SLOT_H
#define HG_SIM_AI_UNIT_SLOT_H
#include <stdint.h>
#include "../debug/model_add.h"

/*
 * 1 when `slot` is at most Group_LeaderCount() - 1 (or is 4) and the record that
 * Unit_FindBySlot(slot) finds exists and its word +0x1a6 is not 0xc; otherwise 0.
 */
int __cdecl Unit_SlotUsable(int slot);

#endif
