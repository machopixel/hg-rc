#include <string.h>
#include "fmt_double.h"
#include "crt_c.h"
#include "../util/access.h"
#include "hg_heap.h"
#include "../data/crt.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x101003e0
void *__cdecl Heap_Realloc(void *block, uint32_t size)
{
    if (block == NULL)
        return Heap_Malloc(size);
    /* C runtime replacement: standard C (crt/hg_heap.h). The original's small-block heap and HeapReAlloc
       path is not part of the port. */
    return hg_realloc(block, size);
}

// FUNCTION: HGSIM 0x10100580
void *__cdecl Heap_Calloc(uint32_t count, uint32_t size)
{
    return hg_calloc(count, size);  /* C runtime replacement: standard C (crt/hg_heap.h) */
}
