#ifndef HG_SIM_MISSION_OBJECTIVE_IDLE_H
#define HG_SIM_MISSION_OBJECTIVE_IDLE_H
#include <stdint.h>
#include "../hud/hud_restore.h"

/*
 * For each of the first g_missions.sideCount dwords of the table at 0x1017ee40 that is non-zero, counts
 * 0x400 times in an empty loop (only costs time). The loop counter is volatile to keep that.
 */
void __cdecl Objective_IdleLoop(void);

#endif
