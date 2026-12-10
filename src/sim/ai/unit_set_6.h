#ifndef HG_SIM_AI_UNIT_SET_6_H
#define HG_SIM_AI_UNIT_SET_6_H

#include "../util/access.h"
#include <stdint.h>
#include "../util/util.h"

/* the control block's jumpjet_enabled byte (+0x1e) = value */
void __cdecl Unit_SetJumpjetEnabled(UnitPtr obj, unsigned char value);

/* for a non-NULL obj with a control block: its throttle (+8) = 0 and its crouch byte (+0x54) = 0 */
void __cdecl Unit_StopAndStand(UnitPtr obj);

#endif
