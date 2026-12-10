#ifndef HG_SIM_AI_TARGET_NEXT_H
#define HG_SIM_AI_TARGET_NEXT_H
#include "../files/crt_f.h"
#include "../libm/hg_math.h"
#include "ai_state_2.h"
#include <stdint.h>
#include "../hud/hud_draw.h"

/* For the current unit (PTRTAB[[0x1017b8c8]]): steps through the targets with Target_StepCurrentBy (0 first, then 1)
 * until the selection +0xf0 has bit 0x1000 or comes back to the best one, keeping the one with the smallest
 * distance +0xd8. When there is none, or the smallest is above [0x1012bc48], or Unit_ApplySelection refuses it, the
 * old selection is put back (and, when (unit+0x28)->+0x50c was 1, byte +0x46 of unit+0x54 is cleared). */
void __cdecl Target_NextVisible(void);

#endif
