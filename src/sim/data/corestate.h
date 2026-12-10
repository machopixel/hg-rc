/* The game clock's own state: the fields that only src/sim/core uses. They were single globals of 1.2's data (1.2
   0x1010b728.. and 0x107c1f78..). Put back to its starting value by Data_ResetAll. The sim time itself (g_simTime,
   g_frameTime) is shared with the whole game and is still declared in its old header. */
#ifndef HG_SIM_DATA_CORESTATE_H
#define HG_SIM_DATA_CORESTATE_H

#include <stdint.h>

typedef struct GameClock {
    int32_t closed;             /* the four start as -1 (Clock_Close) */
    int32_t gameClock;          /* the timer the sim time is read from (Clock_Frame) */
    int32_t mainTimer;
    int32_t auxTimer;
    uint32_t hold;              /* Clock_Frame: the clock is held */
    uint32_t slow;
    uint32_t simTimePrev;       /* the sim time of the frame before */
    uint32_t modeSaved;         /* the timer mode kept while the clock is held */
} GameClock;

extern GameClock g_clock;

#endif
