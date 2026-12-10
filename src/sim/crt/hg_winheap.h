/*
 * The game's Windows-style heaps: HeapCreate / HeapAlloc / HeapReAlloc /
 * HeapFree / HeapSize / HeapValidate / HeapDestroy on the standard C library. SimMain makes seven heaps (the game
 * heap [0x1017b8f8] is one of them) and frees each as a whole with HeapDestroy at the end, so every block is kept in
 * its heap's list.
 *
 * A handle is the heap's own pointer (HgHeap). Flags as Windows': 8 (HEAP_ZERO_MEMORY) clears a
 * new block or the grown part of a resized one, 0x10 (HEAP_REALLOC_IN_PLACE_ONLY) never moves the block; 1
 * (HEAP_NO_SERIALIZE) and 4 (HEAP_GENERATE_EXCEPTIONS) are accepted and change nothing (no lock, as with the
 * game's own flag 1; failures answer 0).
 */
#ifndef HG_SIM_CRT_HG_WINHEAP_H
#define HG_SIM_CRT_HG_WINHEAP_H

#include <stdint.h>

/* a heap's handle: NULL is no heap */
typedef struct HgWinHeap *HgHeap;

#define HG_HEAP_ZERO_MEMORY 0x08u
#define HG_HEAP_REALLOC_IN_PLACE_ONLY 0x10u

/* maximum 0: the heap grows as needed (all 10 of the game's HeapCreate calls); otherwise its blocks never add up
 * to more than maximum bytes (Windows also counts its own overhead, so its limit comes a little sooner). */
HgHeap Hg_HeapCreate(uint32_t options, uint32_t initial, uint32_t maximum);
/* Frees every block of the heap and the heap itself; 1 on success. */
int Hg_HeapDestroy(HgHeap heap);
void *Hg_HeapAlloc(HgHeap heap, uint32_t flags, uint32_t bytes);
/* 1 on success; a null block is a success, as Windows'. */
int Hg_HeapFree(HgHeap heap, uint32_t flags, void *block);
/* The size asked for, 0xffffffff for a block that is not the heap's. */
uint32_t Hg_HeapSize(HgHeap heap, uint32_t flags, const void *block);

#endif
