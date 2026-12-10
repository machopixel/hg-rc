#ifndef HG_SIM_CRT_BOX_NEW_H
#define HG_SIM_CRT_BOX_NEW_H
#include <stdint.h>
#include "../world/box_new.h"

/* HeapFree(game heap, 1, block): no check for NULL (Heap_Free in crt/heap_alloc.h has one). */
void __cdecl Heap_Free_100285a3(void *block);

/* Allocates 0x18 bytes (not zeroed) and sets its six dwords to 0. Returns the block, or NULL. */
void *__cdecl Box_New(void);

#endif
