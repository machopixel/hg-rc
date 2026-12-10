#include "../files/ptrarray_create.h"
#include "../data/ptrarray.h"
#include "../util/access.h"
#include "../crt/crt_c.h"
#include "ptrarray_create.h"

static void *create(int capacity)
{
    PtrArray *arr = Heap_Malloc(sizeof(PtrArray));
    int i;

    /* Bug fix: 1.0 and 1.2 go on and write through a NULL arr here; return 0 instead,
       so the callers' existing checks see the failure (as when the item block cannot be allocated) */
    if (arr == 0)
        return 0;
    arr->count = 0;
    arr->items = (void **)Heap_Malloc((uint32_t)capacity * (uint32_t)sizeof(void *));   /* 4 bytes an item on 32-bit */
    if (arr->items == 0) {
        Heap_FreeBlock((void *)arr);
        return 0;
    }
    arr->capacity = capacity;
    for (i = 0; i < arr->capacity; i++)
        PARR_ITEM(arr, i) = 0;
    return arr;
}

// FUNCTION: HGSIM 0x100bd560
PtrArray *__cdecl PtrArray_Create(void)
{
    return create(0x10);
}

// FUNCTION: HGSIM 0x100bd5fc
PtrArray *__cdecl PtrArray_CreateSized(int n)
{
    return create(n);
}

