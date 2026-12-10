#include <stdint.h>
#include <string.h>

#include "mem.h"
#include "../data/ptrarray.h"
#include "../data/cachewhere.h"
#include "../data/cachetype.h"
#include "../data/cacheitem.h"
#include "../crt/hg_rest.h"
#include "../hud/ai_choose.h"
#include "../crt/crt_c.h"
#include "../data/strings9.h"
static const char g_assertSyscacheFileRecord[24] = {0x43, 0x3a, 0x5c, 0x68, 0x67, 0x5c, 0x4d, 0x65, 0x6d, 0x5c, 0x73, 0x79, 0x73, 0x63, 0x61, 0x63, 0x68, 0x65, 0x2e, 0x63, 0x0, 0x0, 0x0, 0x0};  /* C:\\hg\\Mem\\syscache.c */
static const char g_assertSyscacheFileHash[24] = {0x43, 0x3a, 0x5c, 0x68, 0x67, 0x5c, 0x4d, 0x65, 0x6d, 0x5c, 0x73, 0x79, 0x73, 0x63, 0x61, 0x63, 0x68, 0x65, 0x2e, 0x63, 0x0, 0x0, 0x0, 0x0};  /* C:\\hg\\Mem\\syscache.c */
static const char g_assertObjRecord[4] = {0x6f, 0x62, 0x6a, 0x0};  /* obj */
static const char g_assertObjHash[4] = {0x6f, 0x62, 0x6a, 0x0};  /* obj */

// FUNCTION: HGSIM 0x100b9748
int Cache_StampNewer(const CacheItem *a, const CacheItem *b)
{
    unsigned lowA = a->stamp[0], highA = a->stamp[1];
    unsigned lowB = b->stamp[0], highB = b->stamp[1];

    if (highA < highB || (highA == highB && lowA <= lowB))
        return 0;
    return 1;
}

// FUNCTION: HGSIM 0x100ba1c9
CacheWhere *Cache_FindName(const PtrArray *table, const char *name)
{
    void **names = table->items;
    int i;

    for (i = 0; i < table->count; i++) {
        CacheWhere *entry = names[i];

        if (_stricmp(entry->ext, name) == 0)
            return entry;
    }
    return NULL;
}

/* The three functions the cache frees through, by name (the DLL's entries
   0x100fefe0 / 0x100ff860 / 0x100bd69c). The assert texts are 1.2's own ("obj" and its source path
   "C:\hg\Mem\syscache.c", 1.2 0x10123438..0x1012346f: data/strings9.h) with 1.2's line numbers. */

static void Mem_Free(void *block)
{
    Heap_FreeBlock((void *)block);
}

/* every item freed with the plain free (no item routine), then the array and the list */
static void Mem_FreeList(PtrArray *list)
{
    Array_Free(list, NULL);
}

// FUNCTION: HGSIM 0x100ba631
void Cache_FreeRecord(CacheWhere *record)
{
    if (record == NULL)
        Crt_Assert(g_assertObjRecord, g_assertSyscacheFileRecord, 0xa7);   /* 1.2 0x100a2a2f..3e */
    if (record->dirs != NULL)
        Mem_FreeList(record->dirs);
    if (record != NULL)
        Mem_Free(record);
}

// FUNCTION: HGSIM 0x100ba68e
void Cache_FreeHashTable(CacheType *table)
{
    int bucket;
    CacheReleaseFn freeItem;

    if (table == NULL)
        Crt_Assert(g_assertObjHash, g_assertSyscacheFileHash, 0xb5);   /* 1.2 0x100a2a8e..9d */
    freeItem = table->release;
    if (table->table != 0) {
        for (bucket = 0; bucket < table->buckets; bucket++) {
            CacheItem *node = table->table[bucket];

            while (node != NULL) {
                CacheItem *next = node->next;
                void *item = node->data;

                if (freeItem == NULL) {
                    if (item != NULL)
                        Mem_Free(item);
                } else {
                    freeItem(item);
                }
                Mem_Free(node);
                node = next;
            }
        }
        Mem_Free(table->table);
    }
    if (table->purge != 0) {
        table->purge->count = 0;
        Mem_FreeList(table->purge);
    }
    Mem_Free(table);
}
