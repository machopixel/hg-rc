#ifndef HG_SIM_MISSION_MISSION_CLEAR_3_H
#define HG_SIM_MISSION_MISSION_CLEAR_3_H
#include <stdint.h>
#include "../debug/debug_fix.h"

/*
 * When arg is non-zero sets the type of objective arg of side [g_ownSide]
 * (g_missions) to 0x10000.
 */
void __cdecl Mission_ClearRow(int arg);

#endif
