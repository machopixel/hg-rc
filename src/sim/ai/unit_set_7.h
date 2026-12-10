#ifndef HG_SIM_AI_UNIT_SET_7_H
#define HG_SIM_AI_UNIT_SET_7_H

#include "../util/access.h"
#include <stdint.h>
#include "../files/table_find.h"

/*
 * Sets the pair of 16-bit words at obj + 0x1a0 to (a, b) when the first one is
 * still 0; d is ignored.
 */
void __cdecl Unit_SetPendingOrder(UnitPtr obj, int16_t a, int16_t b, uint8_t d);

/*
 * With index = (short)Group_Leader(obj[8]): unless that is -1 calls
 * Unit_SetPendingOrder(table 0x109e8b40[index], word at rec, word at obj + 0xf0,
 * byte at rec + 4). Returns 0.
 */
int __cdecl Group_LeaderPendingOrder(UnitPtr obj, void *rec);

#endif
