#ifndef HG_SIM_FILES_CACHE_RELEASE_H
#define HG_SIM_FILES_CACHE_RELEASE_H
#include <stdint.h>
#include "../world/cache_release.h"

/* The C library's assertion failure (expression, file, line). */
/* The comparators handed to the table search and the sorted insertion (original routines). */

/* ---- files/cache_release.c ---- */
/*
 * Releases resources from the cache of the extension `ext` (both texts are upper-cased in place): the table
 * is found with Array_BinarySearch in [0x1017d604]; 0x1017b914 is set to the heap of the kind (WTB with 0x1017b904
 * set, XEL, WAV, 3DI, or MLT/TLT/GDF/BWD/SDF when 0x1017b910 is set) while the entries are freed. With a name
 * (8 bytes: two dwords, hashed bucket = (d0 ^ d1) % table[0]) the first unlocked entry (dword +8 <= 0) of that
 * name in its chain is unlinked (prev +0x20, next +0x1c, head in the bucket array +0x10), the counts +8 and
 * +0xc (its size) of the table reduced and the entry freed with Cache_FreeObject(entry, table's +0x20); returns 1,
 * or 0 when there is none. Without a name every unlocked entry is collected into a sorted array of 0x400 (the
 * comparator 0x100b9748; stopping a chain when the array is full) and freed in that order until the cached
 * size +0xc drops below the limit +4; returns 1.
 */
int __cdecl Cache_Release(char *name, char *ext);

#endif
