#ifndef HG_SIM_AI_GROUP_TRY_H
#define HG_SIM_AI_GROUP_TRY_H

#include "../util/access.h"
#include <stdint.h>
#include "../sound/menu_set.h"

/*
 * Runs Group_KeyAllowed(obj[8], value, 2); when that is 0 the result is 0, else when Group_Leader(obj[8]) equals [0x1017b8c8]
 * 0x10020256(4, obj[0x10]) runs. Returns the word `value` (or 0) in the low half of eax; the top half is what the
 * last call left in eax (0 when Group_KeyAllowed returned 0), as in the original.
 */
int __cdecl Group_TryKey(UnitPtr obj, uint16_t value, uint16_t unused);

/* Clears dword (obj[0x54])[8] and obj[0xd4]; when Unit_IsVehicleKind(obj[0]) is non-zero: Unit_RestoreSpeed(obj) if the word obj[0x1a6] is not 0, else 0x10017b3e(obj, 4000.0f). The second argument is not used. */
void __cdecl Ai_StopUnit(UnitPtr obj, int16_t unused);

/* Net_SendGroupOrder(kind, words) when [0x1015ec58] is set; then, for words[0] (signed word) not 0: 0x10016de7(kind, words[1]) when it is 7; for NULL or 0: 0x10016632(kind). */
void __cdecl Group_Order(int kind, const uint16_t *words);

#endif
