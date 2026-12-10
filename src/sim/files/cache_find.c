#include "array_binary.h"
#include "../data/cacheitem.h"
#include "../data/cachetype.h"
#include "../ai/timer_run.h"
#include "../world/str_compare.h"
#include "../world/bits_of.h"
#include "cache_compare.h"
#include "../data/texts.h"
#include "../routines.h"
#include "../data/records9.h"
#include "../crt/str_compare.h"
#include "../util/array_binary.h"

// FUNCTION: HGSIM 0x100baf3f
void *__cdecl Cache_Find(uint32_t *key, const char *ext, uint32_t *out)
{
    CacheType *table = (Array_BinarySearch((void *)g_cacheTypes, ext, (ArrayCompareFn)Cache_CompareTypeKey));
    int32_t bucket;
    CacheItem *entry;

    if (table == 0)
        return 0;
    bucket = (int32_t)(key[0] ^ key[1]) % table->buckets;
    for (entry = CACHE_BUCKET(table, bucket); entry != 0; entry = entry->next) {
        if (Str_CompareN((const char *)entry->key, (const char *)key, 8) == 0) {
            uint64_t stamp;

            entry->uses = entry->uses + 1;
            stamp = Cache_TimeStamp();
            entry->stamp[0] = (uint32_t)stamp;
            entry->stamp[1] = (uint32_t)(stamp >> 32);
            *out = entry->size;
            return entry->data;
        }
    }
    return 0;
}
