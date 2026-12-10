/*
 * Functions of HGSIM.DLL in 0x100bxxxx.
 *
 * A sorted array: the struct is {int capacity, int count, int *items}. The
 * insertion does a binary search with a comparison function of the caller
 * that takes (item, value) and returns a negative number when the item sorts
 * before value, zero when they are equal and a positive number after it.
 */
#ifndef HG_SIM_UNSORTED_100B_W3T_H
#define HG_SIM_UNSORTED_100B_W3T_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

typedef struct SortedArray {
    int32_t capacity;
    int32_t count;
    uint32_t *items;
} SortedArray;

#endif
