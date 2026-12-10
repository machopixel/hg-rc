#ifndef HG_SIM_AI_UNIT_POP_H
#define HG_SIM_AI_UNIT_POP_H

#include "../util/access.h"
#include <stdint.h>
#include "../debug/debug_slot.h"

/* Pops the pair stored at obj+0x180 (count at +0x198) and calls 0x10015630 with it; returns 1 when the stack was empty. */
int __cdecl Unit_PopAction(UnitPtr obj, void *unused);

#endif
