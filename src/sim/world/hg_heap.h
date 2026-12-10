/*
 * The heap helpers.
 */
#ifndef HG_SIM_WIN_W4U_API_H
#define HG_SIM_WIN_W4U_API_H

#include <stdint.h>

#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../../platform/damagelog.h"
#include "../data/game9.h"



/* The game's heap handle (dword 0x1017b8f8), read at every call like the original. */
/* HeapFree(heap, 1, block) and HeapAlloc(heap, 1, bytes): flag 1 only, the memory is not zeroed. */
static inline int W4u_HeapFree(void *block)
{
    return Hg_HeapFree(g_heapCurrent, 1, block);
}

static inline void *W4u_HeapAlloc(uint32_t bytes)
{
    return Hg_HeapAlloc(g_heapCurrent, 1, bytes);
}


#endif
