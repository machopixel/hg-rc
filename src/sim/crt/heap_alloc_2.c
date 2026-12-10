#include "../../platform/plat.h"
#include "heap_alloc.h"
#include "hg_winheap.h"
#include "../util/access.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records9.h"



// FUNCTION: HGSIM 0x100092bd
void __cdecl Heap_Free(void *block)
{
    if (block != 0)
        Hg_HeapFree(g_heapCurrent, 1, block);
}

// FUNCTION: HGSIM 0x10028559
void *__cdecl Heap_AllocZero(unsigned int size)
{
    return Hg_HeapAlloc(g_heapCurrent, 9, size);
}


