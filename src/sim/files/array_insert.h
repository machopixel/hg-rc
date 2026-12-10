/*
 * Functions of HGSIM.DLL in 0x100bxxxx.
 */
#ifndef HG_SIM_UNSORTED_100B_W3P_H
#define HG_SIM_UNSORTED_100B_W3P_H

#include <stdint.h>

/* Sorted array of dwords: dword +0 capacity, +4 count, +8 pointer to the dwords. */
typedef struct SortedList100b {
    int32_t capacity;
    int32_t count;
    void **items;
} SortedList100b;

/*
 * Inserts `value` into the list keeping it ordered by compare(item, value) (negative when the item sorts first;
 * the position comes from a binary search, an equal item is inserted before the one found). Returns 0 when the list
 * is full, else 1.
 */
int __cdecl Array_InsertSorted(SortedList100b *list, void *value, int(__cdecl *compare)(const void *item, const void *value));

#endif
