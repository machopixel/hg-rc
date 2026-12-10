#ifndef HG_SIM_AI_UNIT_CLEAR_2_H
#define HG_SIM_AI_UNIT_CLEAR_2_H

#include "../util/access.h"
#include <stdint.h>
#include "../gear/anim_is.h"

/* The word at obj + 0x198 = 0; returns 1. The second argument is not used. */
int __cdecl Unit_ClearOrders(UnitPtr obj, void *unused);

#endif
