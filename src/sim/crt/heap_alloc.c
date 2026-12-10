#include "crt_c.h"
#include "mem_swap.h"
#include "../util/access.h"
#include "crt_control.h"
#include "hg_heap.h"
#include "crt_str_2.h"
#include <string.h>
#include "../data/records10.h"


// FUNCTION: HGSIM 0x100fde70
void __cdecl Sort_SelectionSort(uint8_t *lo, uint8_t *hi, uint32_t width, W6iCompareFn compare)
{
    uintptr_t first = (uintptr_t)lo;
    uintptr_t last = (uintptr_t)hi;

    while (last > first) {
        uintptr_t largest = first;
        uintptr_t p;

        for (p = first + width; p <= last; p += width) {
            if (compare((const void *)p, (const void *)largest) > 0)
                largest = p;
        }
        Mem_Swap((uint8_t *)largest, (uint8_t *)last, width);
        last -= width;
    }
}

// FUNCTION: HGSIM 0x100fdf00
void *__cdecl Mem_Copy(void *dst, const void *src, uint32_t n)
{
    return memmove(dst, src, n);
}

// FUNCTION: HGSIM 0x100fef30
void *__cdecl Heap_Malloc(uint32_t size)
{
    return hg_malloc(size);     /* C runtime replacement: standard C (crt/hg_heap.h) */
}

// FUNCTION: HGSIM 0x100fefe0
void __cdecl Heap_FreeBlock(void *block)
{
    hg_free(block);  /* C runtime replacement: standard C (crt/hg_heap.h) */
}
