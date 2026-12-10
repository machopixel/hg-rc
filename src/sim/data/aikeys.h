/* The 16-bit values the AI passes around. 1.2
 * returned them in ax and left leftovers (often a pointer's upper half) in the rest of eax; its callers keep only
 * ax (Ai_ChooseOrder 0x100a6956, Ai_OrderKey 0x100a6888), so these are the whole values. */
#ifndef HG_SIM_DATA_AIKEYS_H
#define HG_SIM_DATA_AIKEYS_H

#include <stdint.h>

typedef int16_t AiOrderKey;     /* an AI order key (Ai_ChooseOrder's result); -1: none */
typedef int16_t UnitKey;        /* a unit number | 0x200 (as in the unit's +0x1a6 word); -1: none */
typedef int16_t OrderRow;       /* a row of a unit's order table (+0x278, records of 0x12 bytes); -1: none */

#endif
