#include "heap_free.h"
#include "../world/hg_heap.h"

// FUNCTION: HGSIM 0x100461d0
void __cdecl Heap_Free_100461d0(void *block)
{
    W4u_HeapFree((void *)block);
}
