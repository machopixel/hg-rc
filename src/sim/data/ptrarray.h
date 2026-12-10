/* A pointer array (PtrArray_Create / PtrArray_CreateSized, 0xc bytes): its capacity, the
   items in use, and the item dwords (a separate heap block). */
#ifndef HG_SIM_DATA_PTRARRAY_H
#define HG_SIM_DATA_PTRARRAY_H

#include <stdint.h>
#include "../util/access.h"

typedef struct PtrArray {
    int32_t capacity;       /* +0x0 */
    int32_t count;          /* +0x4 */
    void **items;           /* +0x8: capacity pointers */
} PtrArray;

#if UINTPTR_MAX == 0xffffffffu
#endif

/* item i */
#define PARR_ITEM(p, i) ((p)->items[(i)])

#endif
