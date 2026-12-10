#include "../world/cache_release.h"
#include "../data/ptrarray.h"
#include "../data/cacheitem.h"
#include "../data/cachetype.h"
#include "../ai/array_clear.h"
#include "array_binary.h"
#include "ai_partner.h"
#include "../hud/ai_choose.h"
#include "ptrarray_create.h"
#include "../world/str_compare.h"
#include "../crt/crt_get_2.h"
#include "../util/access.h"
#include "../mem/mem.h"
#include "../crt/hg_rest.h"
#include "cache_compare.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/strings10.h"
#include "../crt/str_compare.h"
#include "cache_release.h"
#include "../misc/ptrarray_create.h"
#include "../util/array_clear_2.h"
static const char g_strXEL[4] = "XEL";  /* XEL (was 0x10150c40) */
static const char g_strWTB[4] = "WTB";  /* WTB (was 0x10150c3c) */
static const char g_strWAV[4] = "WAV";  /* WAV (was 0x10150c44) */
static const char g_strTLT[4] = "TLT";  /* TLT (was 0x10150c50) */
static const char g_strSortList[12] = "sortList";  /* sortList (was 0x10150c84) */
static const char g_strSDFD[4] = "SDF";  /* SDF (was 0x10150c5c) */
static const char g_strP[4] = "p";  /* p (was 0x10150cb4) */
static const char g_strMLT[4] = "MLT";  /* MLT (was 0x10150c4c) */
static const char g_strGDFD[4] = "GDF";  /* GDF (was 0x10150c54) */
static const char g_strCProjxCodeSimMemSyscacheCB[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150c90) */
static const char g_strCProjxCodeSimMemSyscacheC[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150c60) */
static const char g_strBWD[4] = "BWD";  /* BWD (was 0x10150c58) */
static const char g_str3DIB[4] = "3DI";  /* 3DI (was 0x10150c48) */

#define HEAP_KIND g_heapUnpack

static void W9e_Unlink(CacheType *table, CacheItem *entry, int32_t bucket)
{
    if (entry->prev != 0)
        (entry->prev)->next = entry->next;
    else
        CACHE_BUCKET(table, bucket) = 0;
    if (entry->next != 0)
        (entry->next)->prev = entry->prev;
}

static int32_t W9e_Bucket(const CacheType *table, const uint8_t *key)
{
    return (int32_t)(((const u32a *)(const void *)key)[0] ^ ((const u32a *)(const void *)key)[1]) % table->buckets;   /* the 8-character name as two words */
}

// FUNCTION: HGSIM 0x100b9203
int __cdecl Cache_Release(char *name, char *ext)
{
    CacheType *table;
    CacheItem *entry;
    PtrArray *list;      /* a pointer array (PARR) of the entries */
    int32_t i, bucket;

    if (name != 0)
        Crt_StrUpper(name);
    if (ext != 0)
        Crt_StrUpper(ext);
    if (Str_Compare(ext, (g_strWTB)) == 0 && g_heapMediumA != 0)
        HEAP_KIND = g_heapMediumA;
    else if (Str_Compare(ext, (g_strXEL)) == 0)
        HEAP_KIND = g_heapMediumB;
    else if (Str_Compare(ext, (g_strWAV)) == 0)
        HEAP_KIND = g_heapLarge;
    else if (Str_Compare(ext, (g_str3DIB)) == 0)
        HEAP_KIND = g_heapSmall;
    else if (g_heapModels != 0 &&
             (Str_Compare(ext, (g_strMLT)) == 0 || Str_Compare(ext, (g_strTLT)) == 0 ||
              Str_Compare(ext, (g_strGDFD)) == 0 || Str_Compare(ext, (g_strBWD)) == 0 ||
              Str_Compare(ext, (g_strSDFD)) == 0))
        HEAP_KIND = g_heapModels;
    table = (Array_BinarySearch(g_cacheTypes, (const void *)ext, ((ArrayCompareFn)Cache_CompareTypeKey)));
    if (name == 0) {
        list = PtrArray_CreateSized(0x400);
        if (list == 0)
            Crt_Assert((g_strSortList), (g_strCProjxCodeSimMemSyscacheC), 0x207);  /* 1.2 0x100a179f (1.0: 0x205) */
        for (i = 0; i < table->buckets; i++) {
            for (entry = CACHE_BUCKET(table, i); entry != 0; entry = entry->next) {
                if ((int32_t)entry->uses > 0)
                    continue;
                if (PtrArray_Insert(list, entry, ((int(__cdecl *)(const void *, const void *))Cache_StampNewer)) == 0)
                    break;
            }
        }
        for (i = 0; i < list->count; i++) {
            entry = (CacheItem *)PARR_ITEM(list, i);
            if (entry == 0)
                Crt_Assert((g_strP), (g_strCProjxCodeSimMemSyscacheCB), 0x21c);  /* 1.2 0x100a186a (1.0: 0x21a) */
            table->bytes = (uint32_t)((int32_t)table->bytes - (int32_t)entry->size);
            table->count = (uint32_t)((int32_t)table->count - 1);
            W9e_Unlink(table, entry, entry->prev != 0 ? 0 : W9e_Bucket(table, (const uint8_t *)entry->key));
            Cache_FreeObject(entry, table->release);
            if ((int32_t)table->bytes < (int32_t)table->limit)
                break;
        }
        Array_Clear(list);
        Array_Free(list, 0);
        HEAP_KIND = 0;
        return 1;
    }
    bucket = W9e_Bucket(table, (const uint8_t *)name);
    for (entry = CACHE_BUCKET(table, bucket); entry != 0; entry = entry->next) {
        if (Str_CompareN((const char *)entry->key, name, 8) != 0 || (int32_t)entry->uses > 0)
            continue;
        W9e_Unlink(table, entry, bucket);
        table->count = (uint32_t)((int32_t)table->count - 1);
        table->bytes = (uint32_t)((int32_t)table->bytes - (int32_t)entry->size);
        Cache_FreeObject(entry, table->release);
        HEAP_KIND = 0;
        return 1;
    }
    HEAP_KIND = 0;
    return 0;
}
