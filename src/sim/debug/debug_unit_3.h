#ifndef HG_SIM_DEBUG_DEBUG_UNIT_3_H
#define HG_SIM_DEBUG_DEBUG_UNIT_3_H
#include <stdint.h>
#include "../ai/radio_expire.h"
#include "../libm/hg_math.h"

/* Debug_FixUnitMode([0x1015d100]); when that is >= 0, Menu_SetMode6(it, 0). */
void __cdecl Debug_UnitMode6(void);

#endif
