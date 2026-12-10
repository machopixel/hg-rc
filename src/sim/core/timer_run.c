#include "../ai/timer_run.h"
#include "../data/timernode.h"
#include "../misc/fns_1004.h"
#include "timer_remove.h"
#include "../fx/vec_length.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../data/shots.h"
#include "../data/states.h"
#include "../data/sim9.h"
#include "timer_run.h"

// FUNCTION: HGSIM 0x100cc863
void __cdecl Timer_RunNode(void *list, TimerNode *node)
{
    World_Task(WorldTaskRt_Of(node->task), -1, 0, (int)g_simTime, (int)node->interval);
}

// FUNCTION: HGSIM 0x100cc887
void __cdecl Timer_RunAll(void *list)
{
    TimerNode *node;

    for (node = *(void *const *)list; node != 0; node = node->next)   /* list: the scene object's first-timer word */
        Timer_RunNode(list, node);
}
