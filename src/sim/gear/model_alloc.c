#include "model_alloc.h"
#include "../crt/heap_alloc.h"
#include "../util/access.h"
#include "../world/str_compare.h"
#include "../crt/hg_winheap.h"
#include "../data/world.h"
#include "../data/scene.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records10.h"

static void release(uint32_t **table)
{
    if (*table != 0) {
        Hg_HeapFree(g_heapCurrent, 1, *table);
        *table = 0;
    }
}

// FUNCTION: HGSIM 0x100b372b
void __cdecl Model_FreeBuffers(void)
{
    if (g_modelPairs.table != 0) {
        Hg_HeapFree(g_heapCurrent, 1, g_modelPairs.table);
        g_modelPairs.table = 0;
    }
    release(&g_nodeIndexTable);
    release(&g_deferredKeys);
    release(&g_nodeValueTable);
    release(&g_deferredIds);
    g_modelPairs.next = 0;
    g_modelPairs.count = 0;
    g_deferredLimit = 0;
    g_deferredMax = g_deferredLimit;
    g_deferredCount = 0;
    g_nodeUsed = (int32_t)(u32a)(g_deferredCount);
}

// FUNCTION: HGSIM 0x100b35b0
int __cdecl Model_AllocBuffers(void)
{
    int ok = 0;
    uint32_t size = 0x9000;

    Model_FreeBuffers();
    g_modelPairs.count = size >> 3;
    g_modelPairs.table = (ModelPair *)Heap_AllocZero(g_modelPairs.count * (uint32_t)sizeof(ModelPair)); /* 0x9000 bytes on 32-bit */
    if (g_modelPairs.table != 0) {
        g_deferredLimit = size >> 2;
        g_deferredMax = g_deferredLimit;
        g_nodeIndexTable = (uint32_t *)Heap_AllocZero(size);
        if (g_nodeIndexTable != 0) {
            g_deferredKeys = (uint32_t *)Heap_AllocZero(size);
            if (g_deferredKeys != 0) {
                g_nodeValueTable = (uint32_t *)Heap_AllocZero(size);
                if (g_nodeValueTable != 0) {
                    g_deferredIds = (uint32_t *)Heap_AllocZero(size);
                    if (g_deferredIds != 0)
                        ok = 1;
                }
            }
        }
    }
    return ok;
}
