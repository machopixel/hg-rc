#ifndef HG_SIM_MISSION_MATCH_WINNER_H
#define HG_SIM_MISSION_MATCH_WINNER_H
#include <stdint.h>
#include "../data/hud.h"
#include "../gear/net_on.h"

/*
 * 0 when [0x101655ac] is -1; otherwise, with rec = 0x109e8b40[[0x101655ac]], 2 when
 * the dword at g_groups[].notLocal + 0x6c * rec[8] is 0 and 3 when not. Only the low byte
 * is the result (the caller masks it); the upper bits of the value returned here
 * are those the original leaves in eax, except for the -1 case where it keeps
 * the caller's eax and this returns 0.
 */
uint32_t __cdecl Match_WinnerSide(void);

#endif
