#include "../ai/array_clear.h"
#include "../data/ptrarray.h"
#include "../data/sceneobject.h"
#include "access.h"
#include "../data/scene.h"
#include "../data/records9.h"
#include "array_clear_2.h"

// FUNCTION: HGSIM 0x100bda4a
void __cdecl Array_Clear(PtrArray *list)
{
    int32_t i;

    /* Bug fix: 1.0 and 1.2 test list only around the count, then read its
       capacity and items anyway; a missing list now does nothing */
    if (list == 0)
        return;
    list->count = 0;
    for (i = 0; i < list->capacity; i++)
        PARR_ITEM(list, i) = 0;
}
