#ifndef HG_SIM_AI_AI_CHOOSE_H
#define HG_SIM_AI_AI_CHOOSE_H

#include "../util/access.h"
#include "../data/aikeys.h"
#include <stdint.h>
#include "../hud/ai_choose.h"

/*
 * An order key (1.2 returned it in ax with leftovers above, never read): -1 unless dword obj+0 is 1 and
 * the dword +0xbdb of the object at +0x28 is not 5. Unit_HasNearEntries(obj) == 1: the pointer +0x27c becomes
 * 0x10151b40 (when it was not; the words +0x1f8 and +0x1fa become 0xffff), 0xffff. Result 0: +0x27c becomes
 * 0x10151ae0 + 8 * dword obj+0 (when it was not) and, when the word +0x1fa is -1, the result is 0 without bit 0x200
 * in the word +0x1aa, else 2 or 1 by Unit_IsVehicleKind(dword +0 of pointer-table entry (low byte of the word
 * +0x1aa)). Every other case gives -1.
 */
AiOrderKey __cdecl Ai_ChooseOrderFromPartner(UnitPtr obj);

/*
 * Ai_ChooseOrderFromPartner(obj) when that is not -1; otherwise, until one of them gives a value other than -1:
 * Unit_SetTargetKey(obj, word +0x1a8), Ai_PendingOrder, Ai_PartnerOrder, Ai_PartnerKey, Ai_OrderKey. Returns the 16-bit value
 * sign-extended.
 */
int __cdecl Ai_ChooseOrder(UnitPtr obj);

#endif
