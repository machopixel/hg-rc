#ifndef HG_SIM_MISSION_MISSION_CLEAR_H
#define HG_SIM_MISSION_MISSION_CLEAR_H
#include <stdint.h>
#include "../ai/mission_clear.h"

/* Sets the type of objective n of side [g_ownSide] (g_missions) to 0x10000; does nothing for n == 0. */
void __cdecl Mission_ClearObjective(int n);

/* 1 -> 2, 2 -> 1, anything else -> 0. */
int __cdecl Side_Other(int v);

#endif
