/*
 * Functions of HGSIM.DLL in 0x1008xxxx.
 */
#ifndef HG_SIM_UNSORTED_1008_W5Y_H
#define HG_SIM_UNSORTED_1008_W5Y_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* When the dword at 0x1015ecd0 is 0: Sim_100e46d0(0x80, 1) and Audio_MissionPause(). */
void __cdecl Game_PauseTimers(void);

#endif
