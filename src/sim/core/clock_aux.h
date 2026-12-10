#ifndef HG_SIM_CORE_CLOCK_AUX_H
#define HG_SIM_CORE_CLOCK_AUX_H
#include <stdint.h>
#include "core.h"

/*
 * Restarts the clock (Clock_Reset; the original set the step length [0x1015dc70] = 5). When [0x1015dca0] is 0: steps the
 * counters once, allocates three timers (one of counter B, two of counter A)
 * into the three globals, resets all three and sets [0x1015dca0] = 1. Then
 * clears [0x1015dc98], [0x1015dc78] and [0x1015dc7c].
 */
void __cdecl Clock_Restart(void);

/* When [0x1015dca0] is set: frees the three timers, sets g_clock.closed = -1 and clears [0x1015dca0]. */
void __cdecl Clock_Close(void);

/* Timer_Elapsed of the number in g_clock.gameClock. */
int __cdecl Clock_GameElapsed(void);

/* Timer_Elapsed of the number in g_clock.auxTimer. */
int __cdecl Clock_AuxElapsed(void);

#endif
