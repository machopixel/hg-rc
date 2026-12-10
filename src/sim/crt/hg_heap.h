/*
 * C runtime replacement, memory: the game's malloc / free / realloc /
 * calloc on the standard C library. Plain blocks.
 */
#ifndef HG_SIM_CRT_HG_HEAP_H
#define HG_SIM_CRT_HG_HEAP_H

#include <stddef.h>

void *hg_malloc(size_t size);
void *hg_calloc(size_t count, size_t size);
/* Resized (size 0 frees it and answers NULL, as the original). */
void *hg_realloc(void *block, size_t size);
void hg_free(void *block);

#endif
