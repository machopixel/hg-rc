/*
 * Small users of the timer module (core.h). Each keeps the number of a timer in a global of the DLL; the code alone
 * does not say what the timers are for, so the names carry the original address.
 */
#ifndef HG_SIM_CORE_W2B_H
#define HG_SIM_CORE_W2B_H

#include "core.h"

/* Timer_Reset on the timer number in g_clock.auxTimer. */
void __cdecl Clock_ResetD8(void);
/* Timer_Reset on the numbers in g_clock.mainTimer, g_clock.auxTimer and g_clock.gameClock; clears [0x1015dc98] and [0x1015dc78]. */
void __cdecl Clock_ResetAll(void);
/* Timer_Elapsed of the number in g_clock.mainTimer. */
int __cdecl Clock_MainElapsed(void);

#endif
