#include "../files/input_free.h"
#include "../data/resstream.h"
#include "../util/access.h"
#include "../gear/heap_alloc.h"
#include "../data/records10.h"
#include "../crt/heap_alloc_3.h"
#include "input_free.h"

// FUNCTION: HGSIM 0x10053132
void __cdecl Input_FreeBindings(void)
{
    NameNode *block = g_listBlock;
    NameNode *next;

    while (block != 0) {
        next = block->next;
        Heap_FreeRaw(block);
        block = next;
    }
    g_listBlock = 0;
    NAME_LAST = 0;
}
