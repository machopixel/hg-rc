#include "../files/array_binary.h"
#include "../data/ptrarray.h"
#include "../ai/timer_run.h"
#include "../world/str_compare.h"
#include "../world/bits_of.h"
#include "../files/cache_compare.h"
#include "../data/texts.h"
#include "../routines.h"
#include "../data/records9.h"
#include "../crt/str_compare.h"
#include "array_binary.h"

// FUNCTION: HGSIM 0x100bda9f
void *__cdecl Array_BinarySearch(PtrArray *table, const void *key, ArrayCompareFn cmp)
{
    int lo, hi;

    if (table->count == 0)
        return 0;
    lo = 0;
    hi = table->count - 1;
    while (lo <= hi) {
        int mid = (hi + lo) >> 1;
        int result = cmp(PARR_ITEM(table, mid), key);

        if (result == 0)
            return PARR_ITEM(table, mid);
        if (result < 0)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return 0;
}
