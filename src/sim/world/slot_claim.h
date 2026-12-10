#ifndef HG_SIM_WORLD_SLOT_CLAIM_H
#define HG_SIM_WORLD_SLOT_CLAIM_H
#include "../util/access.h"
#include <stdint.h>
#include "../misc/fns.h"
#include "../net/net_on_2.h"

/* Table of 0x7e-byte entries at 0x109b9e20, count at 0x1015ea80. */
void __cdecl Slot_ClaimFree(UnitPtr src);

NodePtr __cdecl Slot_Key(int index);

int __cdecl Slot_FindKey(const void *key);

void __cdecl Slot_SetWord(int index, uint32_t value);

#endif
