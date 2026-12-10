#include "../gear/heap_alloc.h"
#include "heap_alloc.h"
#include <stdint.h>
#include "hg_winheap.h"
#include "../util/access.h"
#include "../data/game9.h"
#include "heap_alloc_3.h"

// FUNCTION: HGSIM 0x100b659a
void *__cdecl Heap_AllocRaw(uint32_t size)
{
    return Hg_HeapAlloc(g_heapCurrent, 1, size);
}

// FUNCTION: HGSIM 0x100a7800
int __cdecl Heap_FreeRaw(void *block)
{
    return Hg_HeapFree(g_heapCurrent, 1, block);
}
