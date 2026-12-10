#include "../world/box_new.h"
#include "../data/quadnode.h"
#include "heap_alloc.h"
#include "../world/hg_heap.h"
#include "../data/records9.h"
#include "box_new.h"

// FUNCTION: HGSIM 0x100285a3
void __cdecl Heap_Free_100285a3(void *block)
{
    W4u_HeapFree((void *)block);
}

// FUNCTION: HGSIM 0x1002f9e0
void *__cdecl Box_New(void)
{
    QuadNode *block = W4u_HeapAlloc(sizeof(HgWord[6]));   /* a QuadNode's bounds only: it must stay the record's first field (layout pass) */

    if (block != 0) {
        block->bounds[4].u32 = 0;
        block->bounds[2].u32 = 0;
        block->bounds[0].u32 = 0;
        block->bounds[5].u32 = 0;
        block->bounds[3].u32 = 0;
        block->bounds[1].u32 = 0;
    }
    return block;
}
