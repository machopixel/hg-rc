#include "../hud/hudobj_set.h"
#include "../data/resnode.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "../data/records9.h"
#include "res_unlink.h"


// FUNCTION: HGSIM 0x10027cce
void __cdecl Res_Unlink(ResNode *node)
{
    if (node->lock.s16 == 1)
        return;
    node->lock.s16 = 1;
    if (node->lruNext != 0)
        (node->lruNext)->lruPrev = node->lruPrev;
    if (node->lruPrev != 0)
        (node->lruPrev)->lruNext = node->lruNext;
    if ((void *)node == g_resItems.first)
        g_resItems.first = node->lruNext;
    if ((void *)node == g_resItems.last)
        g_resItems.last = node->lruPrev;
    node->lruNext = 0;
    node->lruPrev = 0;
}
