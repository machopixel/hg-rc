/* A world task timer (Timer_Add, 0x18 bytes): the task routine, the task's own record
   (Timer_SlotOf gives its address; freed with the timer), how often it runs and when, and the next timer of the
   list. g_timerCurrent is the one running. */
#ifndef HG_SIM_DATA_TIMERNODE_H
#define HG_SIM_DATA_TIMERNODE_H

#include <stdint.h>
#include "../util/access.h"

typedef struct TimerNode {
    uint32_t task;          /* +0x0: the routine (RT_*, World_Task), 0 none */
    void *data;          /* +0x4: the task's record (MotionTask, TurnTask, PathTask, ...), freed with the timer */
    uint32_t interval;      /* +0x8 */
    uint32_t lastRun;       /* +0xc: g_simTime of its last run */
    HgWord due;             /* +0x10: g_simTime when it runs next */
    struct TimerNode *next; /* +0x14 */
} TimerNode;



#endif
