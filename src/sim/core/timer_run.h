#ifndef HG_SIM_CORE_TIMER_RUN_H
#define HG_SIM_CORE_TIMER_RUN_H
#include <stdint.h>
#include "../ai/timer_run.h"

struct TimerNode;
/* Calls the function stored at node+0 with (-1, 0, [0x1015dc78], node+8). `list` is unused. */
void __cdecl Timer_RunNode(void *list, struct TimerNode *node);

/* Timer_RunNode(list, node) for every node of the chain that starts at *list (next at +0x14). */
void __cdecl Timer_RunAll(void *list);

#endif
