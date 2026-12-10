#ifndef HG_SIM_AI_AI_PARTNER_H
#define HG_SIM_AI_AI_PARTNER_H

#include "../util/access.h"
#include <stdint.h>
#include "../files/ai_partner.h"

/*
 * 16-bit result (the callers store ax only; the upper half of eax is whatever the original had there, so the
 * check compares the sign-extended low word): -1 unless the dword obj+0 is 1; then 10 when Unit_CanAct(obj+0x28)
 * is non-zero, else 0 without a partner object (word obj+0x1aa bit 0x200 selects pointer-table entry
 * low byte of it), or when Unit_IsVehicleKind(partner[0]) is set, or when partner[0] == 1 and bit 0x20 of the word +0x560
 * of the partner's +0x28 is set; otherwise, while the float obj+0xd4 is not above 1000.0 [g_stateThousand]: 0x15 when
 * Rand_Mod(0x13) == 3, else 0x14 when Ai_RandomFlee(obj+0x28) is non-zero, else -1.
 */
int16_t __cdecl Ai_PartnerOrder(UnitPtr obj);

#endif
