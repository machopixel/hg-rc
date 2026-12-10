#include "../files/array_insert.h"
#include "access.h"
#include "x87_less.h"
#include "../data/renderconst.h"
#include "../data/records9.h"

// FUNCTION: HGSIM 0x100bdc5d
int __cdecl Array_InsertSorted(SortedList100b *list, void *value, int(__cdecl *compare)(const void *item, const void *value))
{
    int32_t low;
    int32_t high;
    int32_t mid;
    int32_t result;
    int32_t k;

    if (list->count >= list->capacity)
        return 0;
    if (list->count == 0) {
        list->items[0] = value;
        list->count++;
        return 1;
    }
    low = 0;
    high = list->count - 1;
    result = 0;
    mid = 0;
    while (high >= low) {
        mid = (high + low) >> 1;
        result = compare(list->items[mid], value);
        if (result == 0)
            break;
        if (result < 0)
            low = mid + 1;
        else
            high = mid - 1;
    }
    if (result < 0)
        mid++;
    for (k = list->count; k > mid; k--)
        list->items[k] = list->items[k - 1];
    list->items[mid] = value;
    list->count++;
    return 1;
}
