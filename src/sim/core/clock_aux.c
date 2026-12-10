#include "../ai/clock_aux.h"
#include "../util/access.h"
#include "../data/timers.h"
#include "../data/sim9.h"
#include "clock_aux.h"

#define TIMER_B g_clock.mainTimer
#define TIMER_A1 g_clock.gameClock
#define TIMER_A2 g_clock.auxTimer
#define TIMERS_READY ((s32a)g_timersReady)

// FUNCTION: HGSIM 0x1002a8c2
void __cdecl Clock_Restart(void)
{
    /* the original stored the step length 5 (a 64-bit word, 0x1015dc70) here: now the clock's own constant; its
       last tick starts afresh, as a fresh load of the DLL had it */
    Clock_Reset();
    if (TIMERS_READY == 0) {
        Timer_Step();
        TIMER_B = (int16_t)Timer_Alloc(0x100); /* the original sign-extends the 16-bit number */
        TIMER_A1 = (int16_t)Timer_Alloc(0x80);
        TIMER_A2 = (int16_t)Timer_Alloc(0x80);
        Timer_Reset(TIMER_B);
        Timer_Reset(TIMER_A2);
        Timer_Reset(TIMER_A1);
        g_timersReady = (uint32_t)(s32a)(1);
    }
    g_clock.simTimePrev = (uint32_t)(s32a)(0);
    g_simTime = (uint32_t)(s32a)(0);
    g_realTime = (uint32_t)(s32a)(0);
}

// FUNCTION: HGSIM 0x1002ab26
void __cdecl Clock_Close(void)
{
    if (TIMERS_READY != 0) {
        Timer_Free(TIMER_B);
        Timer_Free(TIMER_A2);
        Timer_Free(TIMER_A1);
        g_clock.closed = -1;
        g_timersReady = (uint32_t)(s32a)(0);
    }
}

// FUNCTION: HGSIM 0x1002ab9d
int __cdecl Clock_GameElapsed(void)
{
    return Timer_Elapsed(TIMER_A1);
}

// FUNCTION: HGSIM 0x1002abb0
int __cdecl Clock_AuxElapsed(void)
{
    return Timer_Elapsed(TIMER_A2);
}
