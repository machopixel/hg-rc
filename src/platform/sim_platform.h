/*
 * The game's heaps behind one thin interface (src/sim/platform/sim_platform_iat.c). The heaps are our own
 * (src/sim/crt/hg_winheap.c); a heap is its own pointer.
 */
#ifndef HG_PLATFORM_SIM_PLATFORM_H
#define HG_PLATFORM_SIM_PLATFORM_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

struct HgWinHeap;     /* a heap (src/sim/crt/hg_winheap.h) */

struct HgWinHeap *__cdecl SimPlat_HeapCreate(uint32_t options, uint32_t initial, uint32_t maximum);
void *__cdecl SimPlat_HeapAlloc(struct HgWinHeap *heap, uint32_t flags, uint32_t bytes);
int32_t __cdecl SimPlat_HeapDestroy(struct HgWinHeap *heap);

#endif
