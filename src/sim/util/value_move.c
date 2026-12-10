#include "../gfx/lzw_add.h"
#include "../data/valuemove.h"
#include "../data/units.h"
#include "access.h"
#include "../net/net_send.h"
#include "../data/menu.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records10.h"
#include "value_move_linear.h"

// FUNCTION: HGSIM 0x10047af2
int32_t __cdecl Value_MoveLinear(void *rec)
{
    ValueMove *p = (ValueMove *)rec;
    int32_t distance = (int32_t)((uint32_t)p->target - (uint32_t)p->current);

    if (distance != 0) {
        int32_t passed = (int32_t)(g_simTime - (uint32_t)p->time);
        int32_t step = (int32_t)((uint32_t)distance * (uint32_t)passed) / p->duration;

        if ((distance < 0 && step <= distance) || (distance > 0 && step >= distance))
            p->current = p->target;
        else
            p->current = (int32_t)((uint32_t)p->current + (uint32_t)step);
    }
    p->time = (int32_t)g_simTime;
    return p->current;
}

// FUNCTION: HGSIM 0x1004d27a
int __cdecl Word_High(int value)
{
    return value >> 16;
}
