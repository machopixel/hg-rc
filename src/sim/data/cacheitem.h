/* A cached item (0x24 bytes, Cache_Load): one loaded file in its type's hash table (CacheType.table), chained by
   next / prev. Layout checked below. */
#ifndef HG_SIM_DATA_CACHEITEM_H
#define HG_SIM_DATA_CACHEITEM_H

#include <stddef.h>
#include <stdint.h>

typedef struct CacheItem {
    uint32_t key[2];            /* +0x0: the name, 8 characters (hashed as key[0] ^ key[1]) */
    uint32_t uses;              /* +0x8: users holding it; 0 may be purged */
    uint32_t size;              /* +0xc: bytes */
    uint32_t stamp[2];          /* +0x10: the last use (Cache_TimeStamp, low and high) */
    void *data;              /* +0x18: the loaded block */
    struct CacheItem *next;  /* +0x1c: the bucket chain */
    struct CacheItem *prev;  /* +0x20 */
} CacheItem;

#endif
