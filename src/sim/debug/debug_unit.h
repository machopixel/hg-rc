#ifndef HG_SIM_DEBUG_DEBUG_UNIT_H
#define HG_SIM_DEBUG_DEBUG_UNIT_H
#include <stdint.h>
#include "../misc/debug_unit.h"

/* v = Debug_FixUnitMode([0x1015d100]); when v >= 0 (signed) runs 0x10010700(v, 0). */
void __cdecl Debug_UnitMode5(void);

/* When Unit_SlotUsable(4) is non-zero runs 0x10016117(4, 5). */
void __cdecl Debug_SelectSlot4(void);

/* Like Debug_UnitMode5 but with 0x100105cb(v, 0). */
void __cdecl Debug_UnitMode1(void);

#endif
