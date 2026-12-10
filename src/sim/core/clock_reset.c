#include "clock_reset.h"
#include "../data/timers.h"
#include "../data/sim9.h"

#define TIMER_D0 (g_clock.gameClock)
#define TIMER_D4 (g_clock.mainTimer)
#define TIMER_D8 (g_clock.auxTimer)

// FUNCTION: HGSIM 0x1002abc3
void __cdecl Clock_ResetD8(void)
{
    Timer_Reset(TIMER_D8);
}

// FUNCTION: HGSIM 0x1002abd6
void __cdecl Clock_ResetAll(void)
{
    Timer_Reset(TIMER_D4);
    Timer_Reset(TIMER_D8);
    Timer_Reset(TIMER_D0);
    g_clock.simTimePrev = 0;
    g_simTime = g_clock.simTimePrev;
}

// FUNCTION: HGSIM 0x1002ac1b
int __cdecl Clock_MainElapsed(void)
{
    return Timer_Elapsed(TIMER_D4);
}
