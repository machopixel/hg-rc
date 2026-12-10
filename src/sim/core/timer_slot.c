#include "../util/util.h"
#include "../data/timernode.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../util/access.h"
#include "../data/readout.h"
#include "timer_slot.h"

// FUNCTION: HGSIM 0x100cc8ba
void **__cdecl Timer_SlotOf(TimerNode *p)
{
    return &p->data;   /* the task's record */
}

// FUNCTION: HGSIM 0x100cc6e0
TimerNode *__cdecl Timer_Current(void)
{
    return g_timerCurrent;
}
