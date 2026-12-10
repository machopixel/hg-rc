/*
 * 0x100c476c and the list walk 0x100cc863 / 0x100cc887.
 */
#ifndef HG_SIM_UNSORTED_100C_W3O_H
#define HG_SIM_UNSORTED_100C_W3O_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Like the sweep in mission/match_count.h over the records at g_shots: returns 1 if some record with a
 * non-zero dword at +0x3c whose +0x50 maps (Unit_SideOf) to a different value than obj+4 does has
 * dist <= the float at g_state50000 (dist = Vec_Length of obj+0x58.. minus the dwords Node_GetPosition reads
 * from the object at +0x3c) and rec+0x18.. dotted with that difference greater than the float at g_stateZero.
 */
int __cdecl Ai_ShotsNear(UnitPtr obj);

#endif
