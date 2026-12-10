#ifndef HG_SIM_GEAR_GEAR_APPLY_H
#define HG_SIM_GEAR_GEAR_APPLY_H
#include <stdint.h>
#include "../ai/gear_apply.h"

struct DesignRecord;
/*
 * Calls 0x1005a91a(obj, i, 0) for i = 0.. while the 0x20-byte entries at [obj+0x88]+0x7c have a non-zero first byte
 * (at most 4; an entry 'g' or 'G' first is skipped); [0x101c42a0] is put back after every call but the first.
 * Returns the number of calls.
 */
int __cdecl Gear_ApplyParts(struct DesignRecord *obj);

#endif
