/* C runtime replacement, memory: see hg_heap.h. */
#include <stdint.h>
#include <stdlib.h>
#include "hg_heap.h"

/* No head in front of the blocks. The sizes the original refused stay refused. */
#define HG_HEAP_MAX 0xffffffe0u

void *hg_malloc(size_t size)
{
    if (size > HG_HEAP_MAX)
        return NULL;
    /* malloc(0) gives a block, as the original's (it rounds 0 up to one paragraph) */
    return malloc(size != 0 ? size : 1);
}

void *hg_calloc(size_t count, size_t size)
{
    size_t n = count * size;

    if (size != 0 && n / size != count)
        return NULL;
    if (n > HG_HEAP_MAX)
        return NULL;
    return calloc(1, n != 0 ? n : 1);
}

void *hg_realloc(void *block, size_t size)
{
    if (block == NULL)
        return hg_malloc(size);
    if (size == 0) {
        hg_free(block);
        return NULL;
    }
    if (size > HG_HEAP_MAX)
        return NULL;
    return realloc(block, size);   /* NULL leaves the old block, as the original */
}

void hg_free(void *block)
{
    free(block);
}
