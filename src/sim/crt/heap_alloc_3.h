#ifndef HG_SIM_CRT_HEAP_ALLOC_3_H
#define HG_SIM_CRT_HEAP_ALLOC_3_H
#include <stdint.h>
#include "../gear/heap_alloc.h"

/* HeapAlloc(game heap, 1, size): a block that is NOT zero-filled (flag 1 is HEAP_NO_SERIALIZE). Returns the block or NULL. */
void *__cdecl Heap_AllocRaw(uint32_t size);

/* HeapFree(game heap, 1, block) with no NULL check; returns what HeapFree returns. */
int __cdecl Heap_FreeRaw(void *block);

#endif
