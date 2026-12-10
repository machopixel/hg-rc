/* A resource cache type (0x24 bytes; g_cacheTypes holds them sorted by name): one file extension's share of the cache,
   its hash table of cached items and its limits (Cache_Load / Cache_Release / Cache_ReadConfig). Layout checked below.
   */
#ifndef HG_SIM_DATA_CACHETYPE_H
#define HG_SIM_DATA_CACHETYPE_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

/* the routine a cache type frees an item's data with (Cache_LoadItem's argument) */
typedef void(__cdecl *CacheReleaseFn)(void *data);

struct CacheItem;
typedef struct CacheType {
    int32_t buckets;            /* +0x0: hash table size (0x400 by default, -1 in the config means that) */
    uint32_t limit;             /* +0x4: bytes it may hold (0x100000 by default) */
    uint32_t count;             /* +0x8: items held */
    uint32_t bytes;             /* +0xc: bytes held */
    struct CacheItem **table;   /* +0x10: the bucket table (buckets pointers; item chains linked at an item's +0x1c) */
    struct PtrArray *purge;     /* +0x14: the purge list (PtrArray_Create) */
    char name[8];               /* +0x18: the extension, upper case, not zero-ended at 8 */
    CacheReleaseFn release;     /* +0x20: the routine that frees an item, 0 none */
} CacheType;
#if UINTPTR_MAX == 0xffffffffu
typedef char CacheType_name_At[offsetof(CacheType, name) == 0x18 ? 1 : -1];
typedef char CacheType_Size[sizeof(CacheType) == 0x24 ? 1 : -1];
#endif

/* bucket i of a cache type's hash table (the chain head, 0 none) */
#define CACHE_BUCKET(t, i) ((t)->table[(i)])

#endif
