#include "res_collect.h"
#include "../data/resnode.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "node_set.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../debug/debug_log_2.h"

// FUNCTION: HGSIM 0x10027c70
void __cdecl Res_MarkUnused(ResNode *node)
{
    if (node->lock.s16 == 0)
        return;
    node->lock.s16 = 0;
    if (g_resItems.last != 0)
        g_resItems.last->lruNext = node;
    node->lruPrev = g_resItems.last;
    g_resItems.last = node;
    node->lruNext = 0;
    if (g_resItems.first == 0)
        g_resItems.first = node;
}

// FUNCTION: HGSIM 0x10027d77
void __cdecl Res_CollectUnused(void)
{
    int bucket;

    g_resItems.first = 0;
    g_resItems.last = 0;
    for (bucket = 0; bucket < RES_BUCKETS; bucket++) {
        ResNode *node = RES_CHAIN(bucket);

        while (node != 0) {
            if (node->lock.s16 == 0) {
                node->lock.s16 = 1;
                Res_MarkUnused((void *)(uintptr_t)node);
            }
            node = node->hashNext;
        }
    }
}

// FUNCTION: HGSIM 0x10027f33
ResNode *__cdecl Res_Find(int key, const void *name)
{
    int32_t sum;
    ResNode *node;

    if (key < 0)
        return 0;
    sum = (int32_t)((uint32_t)key + (uint32_t)(int32_t)(int8_t)U8(name, 0) + (uint32_t)(int32_t)(int8_t)U8(name, 1) +
                    (uint32_t)(int32_t)(int8_t)U8(name, 2) + (uint32_t)(int32_t)(int8_t)U8(name, 3));
    node = RES_CHAIN((uint32_t)(sum % RES_BUCKETS));
    while (node != 0) {
        if (node->id == (uint32_t)key && node->type == U32(name, 0))
            break;
        node = node->hashNext;
    }
    return node;
}

// FUNCTION: HGSIM 0x1002828e
void __cdecl Res_Unuse(int key, const void *name)
{
    void *node;

    Debug_LogNone();
    node = Res_Find(key, name);
    if (node != 0)
        Res_MarkUnused(node);
}
