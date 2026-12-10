#ifndef HG_SIM_AI_GROUP_RENUMBER_H
#define HG_SIM_AI_GROUP_RENUMBER_H
#include <stdint.h>
#include "../gear/group_renumber.h"

/*
 * val == -1: stores -1 as the current record of group `index` and returns 0. Otherwise, when val < [0x1015dc64]
 * and index < 16: stores val, subtracts from the 8 floats at 0x109b8430 and the 8 at 0x109b8450 (+ index * 0x74)
 * the value of element (record val)[0x10] of each, and returns 1; else 0.
 */
int __cdecl Group_SetLeader(int index, int val);

/*
 * Numbers the records of group `index`: the current record (Group_Leader, else Group_PickLeader) gets +0x10 = 0, the
 * other usable ones (+0 == 1, word +0x1c without bits 6) 1, 2, ...; the fifth one gets 4 when the flag +8 is set.
 * Returns 0 when there is no current record to be found, else 1. The 16-bit counters wrap like the original's.
 */
int __cdecl Group_Renumber(int index);

#endif
