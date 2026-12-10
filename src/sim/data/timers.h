/* The game's timers data, named (were HGSIM.DLL data addresses). */
#ifndef HG_SIM_DATA_TIMERS_H
#define HG_SIM_DATA_TIMERS_H

#include "corestate.h"

#include <stdint.h>

/* The timer module's state (core/timer.c), one block in the original's order (was 0x1015317c..0x10153387; a slot
   scan runs on past a table's end into the next field, as in the original). Timers with bit 7 (0x80..) count with
   the high counter, the others with the low one. */
typedef struct TimerState {
    uint32_t flags;             /* 0x200 stops the high counter, 0x100 the low one (was 0x1015317c) */
    uint32_t slotsHigh[64];     /* the start counts of timers 0x80.. (was 0x10153180) */
    uint32_t slotsLow[64];      /* the start counts of timers 0.. (was 0x10153280) */
    uint32_t counterHigh;       /* (was 0x10153380) */
    uint32_t counterLow;        /* (was 0x10153384) */
} TimerState;
extern TimerState g_timerState;

#endif
