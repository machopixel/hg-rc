#ifndef HG_SIM_MISSION_MISSION_CLEAR_2_H
#define HG_SIM_MISSION_MISSION_CLEAR_2_H
#include <stdint.h>
#include "../ai/unit_has.h"
#include <stddef.h>

/* With non-zero index: sets the type of objective index of side [g_ownSide] (g_missions) to 0x10000. */
void __cdecl Mission_ClearRowB(int index);

#endif
