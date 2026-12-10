#include "timer_remove.h"
#include "../data/timernode.h"
#include "../util/access.h"
#include "../gear/heap_alloc.h"
#include "../data/readout.h"
#include "../data/sim9.h"
#include "../crt/heap_alloc_3.h"
#include "../gear/anim_parse_2.h"

#define PTR(v) ((void *)(uintptr_t)HG_NOT_UNIT(v))
#define TICK g_simTime
#define CURRENT g_timerCurrent

int __cdecl Anim_ParseMotionRecord(int mode, char *text, int32_t time);
int __cdecl Anim_ParseNumberRecord(int mode, char *text, int n, int div);
int __cdecl Anim_ParseTurnRecord(int mode, char *text, int32_t time);
int __cdecl Anim_ParseNameRecord(int mode, char *text);
int __cdecl Task_FollowPath(int mode, char *text, int32_t time);

/* The world file's task routines (W15_TaskRoutine: TSK kinds 0, 1, 2, 4, 5). The original called the node's word
   with (command, arg, tick, interval); each routine takes the arguments it uses. */
int __cdecl World_Task(WorldTaskRt task, int command, char *text, int tick, int interval)
{
    switch (task.id) {
    case RT_Anim_ParseMotionRecord:
        return Anim_ParseMotionRecord(command, text, tick);
    case RT_Anim_ParseNumberRecord:
        return Anim_ParseNumberRecord(command, text, tick, interval);
    case RT_Anim_ParseTurnRecord:
        return Anim_ParseTurnRecord(command, text, tick);
    case RT_Anim_ParseNameRecord:
        return Anim_ParseNameRecord(command, text);
    case RT_Task_FollowPath:
        return Task_FollowPath(command, text, tick);
    }
    return 0;
}

// FUNCTION: HGSIM 0x100cc79a
void __cdecl Timer_Remove(TimerNode **list, TimerNode *node)
{
    TimerNode *n = node;
    TimerNode *prev;

    if (n == 0)
        return;
    if (n == list[0]) {
        list[0] = n->next;
    } else {
        for (prev = list[0]; prev != 0; prev = prev->next) {
            if (prev->next == n) {
                prev->next = n->next;
                break;
            }
        }
    }
    CURRENT = n;
    World_Task(WorldTaskRt_Of(n->task), 2, 0, (int)TICK, (int)n->interval);
    Heap_FreeRaw(PTR(n->data));
}

// FUNCTION: HGSIM 0x100cc830
void __cdecl Timer_RemoveAll(TimerNode **list)
{
    TimerNode *n;

    for (n = list[0]; n != 0; n = n->next)
        Timer_Remove(list, n);
}

// FUNCTION: HGSIM 0x100cc6ea
TimerNode *__cdecl Timer_Add(TimerNode **list, WorldTaskRt task, uint32_t interval, char *arg)
{
    TimerNode *node = Heap_AllocRaw(sizeof(TimerNode));

    if (node == 0)
        return 0;
    node->task = task.id;
    node->data = 0;
    node->interval = interval;
    node->lastRun = TICK;
    node->due.u32 = TICK;
    node->next = list[0];
    list[0] = node;
    CURRENT = node;
    if (task.id != RT_NONE && World_Task(task, 0, arg, (int)TICK, (int)interval) == 0) {
        Timer_Remove(list, CURRENT);
        return 0;
    }
    return node;
}

// FUNCTION: HGSIM 0x100cc8c5
void __cdecl Timer_RunDue(TimerNode **list)
{
    for (CURRENT = list[0]; CURRENT != 0; CURRENT = CURRENT->next) {
        if (CURRENT->task != 0 && CURRENT->due.s32 <= (int32_t)TICK) {
            CURRENT->due.u32 = TICK + CURRENT->interval;
            if (World_Task(WorldTaskRt_Of(CURRENT->task), 1, 0, (int)TICK, (int)CURRENT->interval) == 0)
                Timer_Remove(list, CURRENT);
            else
                CURRENT->lastRun = TICK;
        }
    }
}
