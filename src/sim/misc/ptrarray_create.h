#ifndef HG_SIM_MISC_PTRARRAY_CREATE_H
#define HG_SIM_MISC_PTRARRAY_CREATE_H
#include <stdint.h>
#include "../files/ptrarray_create.h"

/*
 * New pointer array of capacity 16 (Heap_Malloc(0xc) and Heap_Malloc(0x40)), count 0, items cleared. Returns 0
 * (after freeing the array) when the item allocation fails; a failed first allocation writes through a null pointer
 * as in the original.
 */
struct PtrArray;
struct PtrArray *__cdecl PtrArray_Create(void);

/* The same with capacity n (items Heap_Malloc(n * 4)). */
struct PtrArray *__cdecl PtrArray_CreateSized(int n);

#endif
