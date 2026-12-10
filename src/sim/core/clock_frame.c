#include "clock_frame.h"
#include "../util/access.h"
#include "../data/timers.h"
#include "../data/netgame.h"
#include "../data/sim9.h"

// FUNCTION: HGSIM 0x1002a983
void __cdecl Clock_Frame(void)
{
    if (g_timersReady == 0)
        return;
    if (g_timerMode == 0) {
        g_simTime = Timer_Elapsed(((uint32_t)g_clock.gameClock));
        if (g_timerWaitMs > 0) {
            while ((int32_t)(g_simTime - g_clock.simTimePrev) < g_timerWaitMs)
                g_simTime = Timer_Elapsed(((uint32_t)g_clock.gameClock));
        }
        if (g_clock.hold != 0) {
            g_clock.modeSaved = g_timerMode;
            g_timerMode = 3;
            Timer_Pause(0x80, 1);
        }
    } else if (g_timerMode == 3) {
        g_simTime += 0xc;
        if (g_clock.hold == 0) {
            g_timerMode = g_clock.modeSaved;
            Timer_Pause(0x80, 0);
            Timer_SetElapsed(((uint32_t)g_clock.gameClock), (int)g_simTime);
        }
    }
    g_frameTime = g_simTime - g_clock.simTimePrev;
    if (g_netActive == 0) {
        if (g_timerFast != 0) {
            g_frameTime = g_frameTime << 3;
            g_simTime += g_frameTime;
            Timer_SetElapsed(((uint32_t)g_clock.gameClock), (int)g_simTime);
        } else if (g_clock.slow != 0) {
            g_frameTime = (uint32_t)(s32a)(((s32a)g_frameTime) >> 2);
            g_simTime += g_frameTime;
            Timer_SetElapsed(((uint32_t)g_clock.gameClock), (int)g_simTime);
        }
    }
    if (((s32a)g_frameTime) <= 0) {
        g_frameTime = 0;
        g_simTime = g_clock.simTimePrev;
    }
    g_clock.simTimePrev = g_simTime;
}
