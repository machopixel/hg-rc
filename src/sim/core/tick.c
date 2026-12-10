/*
 * The simulation clock. The simulation runs at a fixed rate,
 * one step every CLOCK_STEP_MS milliseconds of real time, whatever the frame rate: SimMain calls Clock_RunSteps once
 * a frame and it runs one step for every whole step length since the last call, keeping the remainder.
 *
 * The state is this file's own. In the original (0x1002a7e0) the step length was a 64-bit word at 0x1015dc70 that
 * only the timer start Clock_Restart wrote (always 5) and only this function read, and the last tick a 64-bit word
 * at 0x1015dca8 that only this function used, zero only because the DLL was loaded for each mission. Clock_Reset,
 * called by the timer start, clears it at every sim start.
 */
#include "core.h"
#include "../../platform/plat.h"
#include "../debug/replay.h"

#define CLOCK_STEP_MS 5u        /* 200 steps a second */

static uint64_t s_lastTick;     /* the clock at the last whole step; 0 before the first call */

void Clock_Reset(void)
{
    s_lastTick = 0;
}

// FUNCTION: HGSIM 0x1002a7e0
void Clock_RunSteps(void)
{
    uint64_t now = Plat_TicksMs64();
    uint64_t elapsed = 0;
    uint64_t steps, i;

    steps = 0;
    if (s_lastTick != 0) {
        elapsed = now - s_lastTick;
        steps = elapsed / CLOCK_STEP_MS;
    }
    steps = Replay_Steps(steps);    /* the replay test (debug/replay.h): recorded, or read back */
    for (i = 0; i < steps; i++)
        Timer_Step();
    /*
     * The original leaves the elapsed time unset on the very first call, so the
     * remainder it keeps is whatever was on the stack (never more than a step
     * length). Zero elapsed time starts the count at the current time.
     */
    s_lastTick = now - elapsed % CLOCK_STEP_MS;
}
