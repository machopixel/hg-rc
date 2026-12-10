/*
 * Original 0x100bd76b..0x100beee4.
 */
#ifndef HG_SIM_UNSORTED_100B_W3S_H
#define HG_SIM_UNSORTED_100B_W3S_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

struct PtrArray;
/*
 * arr = { int capacity; int count; uint32_t *items }. Inserts item (non-zero) when count < capacity and returns 1,
 * else 0. Without compare it is appended; with it the item goes before the first existing item for which
 * compare(existing, item) is above 0 (at the end if none), the later items moving up by one.
 */
int __cdecl PtrArray_Insert(struct PtrArray *arr, void *item, int(__cdecl *compare)(const void *, const void *));

#endif
