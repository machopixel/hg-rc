#include "../hud/cache_load.h"
#include "../data/cachewhere.h"
#include "../data/ptrarray.h"
#include "../data/cacheitem.h"
#include "../data/cachetype.h"
#include "../data/crtstream.h"
#include "cache_compare.h"
#include "../ai/array_clear.h"
#include "array_binary.h"
#include "array_insert.h"
#include "ai_partner.h"
#include "../ai/ai_pending.h"
#include "../hud/ai_choose.h"
#include "ptrarray_create.h"
#include "../util/access.h"
#include "node_set.h"
#include "../world/str_compare.h"
#include "../misc/math_abs.h"
#include "crt_str.h"
#include "../crt/crt_c.h"
#include "../crt/crt_f.h"
#include "../crt/crt_str_2.h"
#include "../crt/crt_get_2.h"
#include "../crt/hg_winheap.h"
#include "../world/keyboard_flush.h"
#include "../ai/win_aux.h"
#include "../mem/mem.h"
#include "../crt/hg_rest.h"
#include "crt_f.h"
#include "../crt/crt_f_2.h"
#include "../world/cache_release.h"
#include "hud_draw.h"
#include "../hud/gfx_draw_2.h"
#include "../data/lang.h"
#include "../data/platform.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "../data/texts.h"
#include "../routines.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/strings10.h"
#include "../core/clock_ticks.h"
#include "../crt/crt_f_4.h"
#include "../crt/math_abs.h"
#include "../crt/str_compare.h"
#include "../debug/debug_log_2.h"
#include "cache_choose.h"
#include "cache_free_2.h"
#include "cache_load.h"
#include "cache_release.h"
#include "pack_read.h"
#include "../misc/ptrarray_create.h"
#include "../util/array_binary.h"
#include "../util/array_clear_2.h"
#include "../win/win_aux.h"
static const char g_modeReadBinaryB[4] = "rb";  /* "rb" (was 0x10151164) */
static const char g_formatNameExtB[8] = "%s.%s";  /* "%s.%s" (was 0x1015115c) */
static const char g_modeReadBinary[4] = "rb";  /* "rb" (was 0x1015112c) */
static const char g_formatNameExt[8] = "%s.%s";  /* "%s.%s" (was 0x10151124) */
static const char g_formatLetterName[8] = "%s%c";  /* "%s%c" (was 0x1015111c) */
static const char g_textListBlanksC[4] = " \011";  /* " \011" (was 0x10151014) */
static const char g_textListBlanksB[4] = " \011";  /* " \011" (was 0x10151010) */
static const char g_textListBlanks[4] = " \011";  /* " \011" (was 0x10150fe0) */
static const char g_modeReadList[4] = "r";  /* "r" (was 0x10150fdc) */
static const char g_textSemicolonB[4] = ";";  /* ";" (was 0x10150fa8) */
static const char g_textSemicolon[4] = ";";  /* ";" (was 0x10150f78) */
static const char g_textEquals[4] = "=";  /* "=" (was 0x10150eec) */
static const char g_nameWhere[8] = "where";  /* "where" (was 0x10150ee4) */
static const char g_modeReadWhere[4] = "r";  /* "r" (was 0x10150ee0) */
static const char g_textEndOfLog[24] = "\n---- End of Log ----\n";  /* "\n---- End of Log ----\n" (was 0x10150c08) */
static const char g_formatTotalMemory[24] = "Total cache memory: %d\n";  /* "Total cache memory: %d\n" (was 0x10150bf0) */
static const char g_formatUnlockedMemory[28] = "Unlocked cache memory: %d\n";  /* "Unlocked cache memory: %d\n" (was 0x10150bd4) */
static const char g_formatLockedMemory[28] = "\nLocked cache memory: %d\n";  /* "\nLocked cache memory: %d\n" (was 0x10150bb8) */
static const char g_formatUnlockItems[24] = "Total unlock item: %d\n";  /* "Total unlock item: %d\n" (was 0x10150ba0) */
static const char g_formatLockItems[24] = "Total lock item: %d\n";  /* "Total lock item: %d\n" (was 0x10150b88) */
static const char g_formatHashItems[32] = "warning hash %d has %d items\n";  /* "warning hash %d has %d items\n" (was 0x10150b68) */
static const char g_formatCacheType[44] = "\ntype=%s\nhashSize=%d\nCache items=%d mem=%d\n";  /* "\ntype=%s\nhashSize=%d\nCache items=%d mem=%d\n" (was 0x10150b3c) */
static const char g_textCacheStatusLog[28] = "---- Cache Status Log ----\n";  /* "---- Cache Status Log ----\n" (was 0x10150b20) */
static const char g_modeCacheStatusLog[4] = "w";  /* "w" (was 0x10150b1c) */
static const char g_strXELD[4] = "XEL";  /* XEL (was 0x101511e4) */
static const char g_strXELC[4] = "XEL";  /* XEL (was 0x101510fc) */
static const char g_strXELB[4] = "XEL";  /* XEL (was 0x10150ce4) */
static const char g_strWhereList[12] = "whereList";  /* whereList (was 0x10150ed4) */
static const char g_strWTBD[4] = "WTB";  /* WTB (was 0x101511e0) */
static const char g_strWTBC[4] = "WTB";  /* WTB (was 0x101510f8) */
static const char g_strWTBB[4] = "WTB";  /* WTB (was 0x10150ce0) */
static const char g_strWAVD[4] = "WAV";  /* WAV (was 0x101511e8) */
static const char g_strWAVC[4] = "WAV";  /* WAV (was 0x10151100) */
static const char g_strWAVB[4] = "WAV";  /* WAV (was 0x10150ce8) */
static const char g_strTypeCache[12] = "typeCache";  /* typeCache (was 0x10150fd0) */
static const char g_strTLTD[4] = "TLT";  /* TLT (was 0x101511f4) */
static const char g_strTLTC[4] = "TLT";  /* TLT (was 0x1015110c) */
static const char g_strTLTB[4] = "TLT";  /* TLT (was 0x10150cf4) */
static const char g_strSortListB[12] = "sortList";  /* sortList (was 0x10150d28) */
static const char g_strSDFG[4] = "SDF";  /* SDF (was 0x10151200) */
static const char g_strSDFF[4] = "SDF";  /* SDF (was 0x10151118) */
static const char g_strSDFE[4] = "SDF";  /* SDF (was 0x10150d00) */
static const char g_strPB[4] = "p";  /* p (was 0x10150d58) */
static const char g_strNodePurgeListB[16] = "node->purgeList";  /* node->purgeList (was 0x1015106c) */
static const char g_strNodePurgeList[16] = "node->purgeList";  /* node->purgeList (was 0x10150e1c) */
static const char g_strNodeList[12] = "node->list";  /* node->list (was 0x10150f40) */
static const char g_strNodeHashB[12] = "node->hash";  /* node->hash (was 0x1015103c) */
static const char g_strNodeHash[12] = "node->hash";  /* node->hash (was 0x10150dec) */
static const char g_strNodeC[8] = "node";  /* node (was 0x10151008) */
static const char g_strNodeB[8] = "node";  /* node (was 0x10150f14) */
static const char g_strNode[8] = "node";  /* node (was 0x10150dc0) */
static const char g_strMLTD[4] = "MLT";  /* MLT (was 0x101511f0) */
static const char g_strMLTC[4] = "MLT";  /* MLT (was 0x10151108) */
static const char g_strMLTB[4] = "MLT";  /* MLT (was 0x10150cf0) */
static const char g_strItemC[8] = "item";  /* item (was 0x101511b8) */
static const char g_strItemB[8] = "item";  /* item (was 0x1015118c) */
static const char g_strItem[8] = "item";  /* item (was 0x10151154) */
static const char g_strGDFG[4] = "GDF";  /* GDF (was 0x101511f8) */
static const char g_strGDFF[4] = "GDF";  /* GDF (was 0x10151110) */
static const char g_strGDFE[4] = "GDF";  /* GDF (was 0x10150cf8) */
static const char g_strFALSED[8] = "FALSE";  /* FALSE (was 0x101510a0) */
static const char g_strFALSEC[8] = "FALSE";  /* FALSE (was 0x10150fa0) */
static const char g_strFALSEB[8] = "FALSE";  /* FALSE (was 0x10150f70) */
static const char g_strFALSE[8] = "FALSE";  /* FALSE (was 0x10150e50) */
static const char g_strCaNode[8] = "caNode";  /* caNode (was 0x10150e7c) */
static const char g_strCProjxCodeSimMemSyscacheCV[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10151194) */
static const char g_strCProjxCodeSimMemSyscacheCU[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10151168) */
static const char g_strCProjxCodeSimMemSyscacheCT[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10151130) */
static const char g_strCProjxCodeSimMemSyscacheCS[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x1015107c) */
static const char g_strCProjxCodeSimMemSyscacheCR[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10151048) */
static const char g_strCProjxCodeSimMemSyscacheCQ[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10151018) */
static const char g_strCProjxCodeSimMemSyscacheCP[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150fe4) */
static const char g_strCProjxCodeSimMemSyscacheCO[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150fac) */
static const char g_strCProjxCodeSimMemSyscacheCN[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150f7c) */
static const char g_strCProjxCodeSimMemSyscacheCM[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150f4c) */
static const char g_strCProjxCodeSimMemSyscacheCL[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150f1c) */
static const char g_strCProjxCodeSimMemSyscacheCK[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150ef0) */
static const char g_strCProjxCodeSimMemSyscacheCJ[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150eb0) */
static const char g_strCProjxCodeSimMemSyscacheCI[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150e58) */
static const char g_strCProjxCodeSimMemSyscacheCH[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150e2c) */
static const char g_strCProjxCodeSimMemSyscacheCG[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150df8) */
static const char g_strCProjxCodeSimMemSyscacheCF[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150dc8) */
static const char g_strCProjxCodeSimMemSyscacheCE[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150d9c) */
static const char g_strCProjxCodeSimMemSyscacheCD[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150d34) */
static const char g_strCProjxCodeSimMemSyscacheCC[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150d04) */
static const char g_strBWDD[4] = "BWD";  /* BWD (was 0x101511fc) */
static const char g_strBWDC[4] = "BWD";  /* BWD (was 0x10151114) */
static const char g_strBWDB[4] = "BWD";  /* BWD (was 0x10150cfc) */
static const char g_str3DIE[4] = "3DI";  /* 3DI (was 0x101511ec) */
static const char g_str3DID[4] = "3DI";  /* 3DI (was 0x10151104) */
static const char g_str3DIC[4] = "3DI";  /* 3DI (was 0x10150cec) */
static const char g_textGenuineIntel[16] = "GenuineIntel";  /* "GenuineIntel" (was 0x10150ea0) */

typedef int(__cdecl *W8yDriverAskFn)(void);
typedef void(__cdecl *W8yDriverRectFn)(uint32_t, uint32_t, uint32_t, uint32_t);
typedef uint64_t(__cdecl *W8yTimeFn)(void);

#define CMP_NAMES ((ArrayCompareFn)Cache_CompareTypeKey)
#define ASSERT_AT(expr, file, line) Crt_Assert((expr), (file), line)

/* the cache's time routine [0x1017d60c] by name (a routine number, src/sim/routines.h) */
uint64_t Cache_TimeStamp(void)
{
    switch (g_fileCache.timeRoutine) {
    case RT_Clock_TicksMs:
        return Clock_TicksMs();
    case RT_Win_TimeGetTime:
        return Win_TimeGetTime();
    }
    return 0;
}

/*
 * The cache heap 0x1017b914 for a resource type name: the first name takes 0x1017b904 (when that heap exists,
 * otherwise the next names are tried), the next three take 0x1017b908, 0x1017b90c, 0x1017b8fc; when 0x1017b910 is
 * set the last five names take it. names[] holds the addresses of the nine texts.
 */
static void pick_heap(const char *type, const char *const *names)
{
    int k;

    if (Str_Compare(type, names[0]) == 0 && g_heapMediumA != 0) {
        g_heapUnpack = g_heapMediumA;
        return;
    }
    if (Str_Compare(type, names[1]) == 0) {
        g_heapUnpack = g_heapMediumB;
        return;
    }
    if (Str_Compare(type, names[2]) == 0) {
        g_heapUnpack = g_heapLarge;
        return;
    }
    if (Str_Compare(type, names[3]) == 0) {
        g_heapUnpack = g_heapSmall;
        return;
    }
    if (g_heapModels == 0)
        return;
    for (k = 4; k < 9; k++) {
        if (Str_Compare(type, ((const char *)(uintptr_t)(names[k]))) == 0) {
            g_heapUnpack = g_heapModels;
            return;
        }
    }
}

static const char *const kRemoveNames[9] = {g_strWTBB, g_strXELB, g_strWAVB, g_str3DIC, g_strMLTB,
                                         g_strTLTB, g_strGDFE, g_strBWDB, g_strSDFE};
static const char *const kLoadNames[9] = {g_strWTBD, g_strXELD, g_strWAVD, g_str3DIE, g_strMLTD,
                                       g_strTLTD, g_strGDFG, g_strBWDD, g_strSDFG};

static void drop_wtb_heap(void)
{
    if (g_heapUnpack == g_heapMediumA) {
        Hg_HeapDestroy(g_heapMediumA);
        g_heapMediumA = 0;
    }
    g_heapUnpack = 0;
}

// FUNCTION: HGSIM 0x100b8ff9
void __cdecl Cache_WriteLog(const char *name)
{
    CrtStream *f = Crt_FOpen(name, g_modeCacheStatusLog);
    int32_t total, used, unused, i, j, k, n1, n2;
    CacheType *type;
    CacheItem *e;

    if (f == 0)
        return;
    Crt_FPrintf(f, g_textCacheStatusLog);
    total = 0;
    used = 0;
    unused = 0;
    for (i = 0; i < g_cacheTypes->count; i++) {
        type = (PARR_ITEM(g_cacheTypes, i));
        Crt_FPrintf(f, g_formatCacheType, type->name, (uint32_t)type->buckets, type->count, type->bytes);
        n1 = 0;
        n2 = 0;
        total = (int32_t)((uint32_t)total + type->bytes);
        for (j = 0; j < type->buckets; j++) {
            k = 0;
            for (e = CACHE_BUCKET(type, j); e != 0; e = e->next) {
                if (e->uses != 0) {
                    n1++;
                    used = (int32_t)((uint32_t)used + e->size);
                } else {
                    n2++;
                    unused = (int32_t)((uint32_t)unused + e->size);
                }
                k++;
            }
            if (k >= 5)
                Crt_FPrintf(f, g_formatHashItems, j, k);
        }
        Crt_FPrintf(f, g_formatLockItems, n1);
        Crt_FPrintf(f, g_formatUnlockItems, n2);
    }
    Crt_FPrintf(f, g_formatLockedMemory, used);
    Crt_FPrintf(f, g_formatUnlockedMemory, unused);
    Crt_FPrintf(f, g_formatTotalMemory, total);
    Crt_FPrintf(f, g_textEndOfLog);
    Crt_FClose(f);
    Debug_LogNone();
}

// FUNCTION: HGSIM 0x100b979f
int __cdecl Cache_DropFree(char *type)
{
    CacheType *t;
    CacheItem *e;
    PtrArray *arr;
    int32_t i;

    if (type != 0)
        Crt_StrUpper(type);
    t = (Array_BinarySearch(g_cacheTypes, (const void *)type, CMP_NAMES));
    pick_heap(type, kRemoveNames);
    if (t == 0) {
        drop_wtb_heap();
        return 0;
    }
    arr = PtrArray_CreateSized(0x400);
    if (arr == 0)
        ASSERT_AT(g_strSortListB, g_strCProjxCodeSimMemSyscacheCC, 0x29d);   /* 1.2 0x100a1d2b (1.0: 0x29b) */
    for (i = 0; i < t->buckets; i++) {
        for (e = CACHE_BUCKET(t, i); e != 0; e = e->next) {
            if ((int32_t)e->uses > 0)
                continue;
            if (PtrArray_Insert(arr, e, 0) == 0)
                break;
        }
    }
    for (i = 0; i < arr->count; i++) {
        e = PARR_ITEM(arr, i);
        if (e == 0)
            ASSERT_AT(g_strPB, g_strCProjxCodeSimMemSyscacheCD, 0x2b2);   /* 1.2 0x100a1df3 (1.0: 0x2b0) */
        t->bytes = t->bytes - e->size;
        t->count = t->count - 1;
        if (e->prev != 0)
            (e->prev)->next = e->next;
        else
            CACHE_BUCKET(t, (int32_t)(e->key[0] ^ e->key[1]) % t->buckets) = 0;
        if (e->next != 0)
            (e->next)->prev = e->prev;
        Cache_FreeObject(e, t->release);
    }
    Array_Clear(arr);
    Array_Free(arr, 0);
    drop_wtb_heap();
    return 1;
}

// FUNCTION: HGSIM 0x100b9b3f
uint32_t __cdecl Cache_Add(void *data, const uint32_t *key, const char *type, uint32_t size)
{
    /* 1.2 (0x100a1f1f): the same code; only its out-of-memory asserts give source lines 2 higher */
    CacheType *t;
    CacheItem *e, *head;
    uint64_t stamp;
    int32_t slot;

    t = (Array_BinarySearch(g_cacheTypes, (const void *)type, CMP_NAMES));
    if (t == 0) {
        Debug_LogNone();
        t = (CacheType *)Heap_Malloc(sizeof(CacheType));
        if (t == 0)
            ASSERT_AT(g_strNode, g_strCProjxCodeSimMemSyscacheCE, 0x2f3);
        Str_CopyN(t->name, type, 8);
        t->release = 0;
        t->buckets = 0x400;
        t->limit = 0x100000;
        t->count = 0;
        t->bytes = 0;
        t->table = Heap_Malloc((uint32_t)t->buckets * (uint32_t)sizeof(t->table[0]));
        if (t->table == 0)
            ASSERT_AT(g_strNodeHash, g_strCProjxCodeSimMemSyscacheCF, 0x2fd);
        Mem_Fill(t->table, 0, (uint32_t)t->buckets * (uint32_t)sizeof(void *));
        t->purge = PtrArray_Create();
        if (t->purge == 0)
            ASSERT_AT(g_strNodePurgeList, g_strCProjxCodeSimMemSyscacheCG, 0x301);
        if (Array_InsertSorted((SortedList100b *)g_cacheTypes, t,
                         ((int(__cdecl *)(const void *, const void *))Cache_CompareTypes)) == 0)
            ASSERT_AT(g_strFALSE, g_strCProjxCodeSimMemSyscacheCH, 0x305);
    }
    if (size + t->bytes >= t->limit)
        Cache_Release((char *)(0), (char *)(t->name));
    t->count = t->count + 1;
    t->bytes = t->bytes + size;
    slot = (int32_t)(key[0] ^ key[1]) % t->buckets;
    e = Heap_Malloc(sizeof(CacheItem));
    if (e == 0)
        ASSERT_AT(g_strCaNode, g_strCProjxCodeSimMemSyscacheCI, 0x31f);
    head = CACHE_BUCKET(t, slot);
    e->uses = 1;
    e->prev = 0;
    if (head == 0) {
        e->next = 0;
    } else {
        e->next = head;
        head->prev = e;
    }
    Str_CopyN((char *)e->key, (const char *)key, 8);
    CACHE_BUCKET(t, slot) = e;
    e->size = size;
    e->data = data;
    stamp = Cache_TimeStamp();
    e->stamp[0] = (uint32_t)stamp;
    e->stamp[1] = (uint32_t)(stamp >> 32);
    return (uint32_t)stamp;
}

// FUNCTION: HGSIM 0x100b9eab
void __cdecl Cache_Start(char *packName, const char *cacheFile)
{
    Mem_Fill(g_cpuVendor, 0, sizeof(g_cpuVendor));
    if (Cache_ChooseClock() != 0) {
        Mem_Move(g_cpuVendor, &g_cpuId.ebx, 4);
        Mem_Move(g_cpuVendor + 4, &g_cpuId.edx, 4);
        Mem_Move(g_cpuVendor + 8, &g_cpuId.ecx, 4);
        g_fileCache.intelCpu =
            Str_CompareNoCase(g_textGenuineIntel, g_cpuVendor) == 0 ? 1 : 0;
    } else {
        g_fileCache.intelCpu = 0;
    }
    if (g_fileCache.intelCpu != 0)
        g_fileCache.timeRoutine = RT_Clock_TicksMs;
    else
        g_fileCache.timeRoutine = RT_Win_TimeGetTime;
    if (packName != 0)
        g_fileCache.pack =
            (uint32_t)Pack_OpenArchive(packName, Cache_Add, (int)Lang_ReadLanguageIni());
    else
        g_fileCache.pack = 0;
    if (g_fileCache.pack == 0)
        Cache_ReadWhere();
    Cache_ReadTypes(cacheFile);
}

// FUNCTION: HGSIM 0x100b9fa5
void __cdecl Cache_ReadWhere(void)
{
    char line[0x100];
    CrtStream *f;
    char *tok;
    CacheWhere *rec;

    g_fileCache.records = PtrArray_CreateSized(0x40);
    if (g_fileCache.records == 0)
        ASSERT_AT(g_strWhereList, g_strCProjxCodeSimMemSyscacheCJ, 0x13a);   /* 1.2 0x100a23a6 (1.0: 0x138) */
    f = Crt_FOpen(g_nameWhere, g_modeReadWhere);
    if (f == 0)
        return;
    Mem_Fill(line, 0, sizeof(line));
    while (Stream_ReadLine(line, 0x100, f) != 0) {
        if (line[0] == '#')
            continue;
        Str_TrimEnd(line);
        tok = Str_NextToken_100fd560(line, g_textEquals);
        Str_CutAtBlank(tok);
        rec = Cache_FindName(g_fileCache.records, tok);
        if (rec == 0) {
            rec = Heap_Malloc(sizeof(CacheWhere));
            if (rec == 0)
                ASSERT_AT(g_strNodeB, g_strCProjxCodeSimMemSyscacheCK, 0x153);   /* 1.2 0x100a248d (1.0: 0x151) */
            Str_CopyN(rec->ext, tok, 8);
            rec->dirs = PtrArray_Create();
            if (rec->dirs == 0)
                ASSERT_AT(g_strNodeList, g_strCProjxCodeSimMemSyscacheCL, 0x157);   /* 1.2 0x100a24ca (1.0: 0x155) */
            if (PtrArray_Insert(g_fileCache.records, rec, 0) == 0)
                ASSERT_AT(g_strFALSEB, g_strCProjxCodeSimMemSyscacheCM, 0x15a);   /* 1.2 0x100a2500 (1.0: 0x158) */
        }
        for (tok = Str_NextToken_100fd560(0, g_textSemicolon); tok != 0;
             tok = Str_NextToken_100fd560(0, g_textSemicolonB)) {
            char *dir = Crt_StrDup(Str_SkipBlanks(tok));

            if (PtrArray_Insert(rec->dirs, dir, 0) == 0)
                ASSERT_AT(g_strFALSEC, g_strCProjxCodeSimMemSyscacheCN, 0x163);   /* 1.2 0x100a2566 (1.0: 0x161) */
        }
    }
    Crt_FClose(f);
}

// FUNCTION: HGSIM 0x100ba304
void __cdecl Cache_ReadTypes(const char *name)
{
    /* 1.2 (0x100a26e4): a guard for a line with hash size 0 (fixed, below); the asserts give 1.2's source lines */
    char line[0x100];
    CrtStream *f;
    char *tok;
    CacheType *t;
    uint32_t old;
    int fresh;

    g_cacheTypes = (void *)PtrArray_CreateSized(0x20);
    if (g_cacheTypes == 0)
        ASSERT_AT(g_strTypeCache, g_strCProjxCodeSimMemSyscacheCO, 0x367);
    f = Crt_FOpen(name, g_modeReadList);
    if (f == 0)
        return;
    while (Stream_ReadLine(line, 0x100, f) != 0) {
        if (line[0] == '#')
            continue;
        tok = Str_NextToken_100fd560(line, g_textListBlanks);
        Str_CutAtBlank(tok);
        t = (Array_BinarySearch(g_cacheTypes, (const void *)tok, CMP_NAMES));
        fresh = t == 0;
        if (t == 0) {
            t = (CacheType *)Heap_Malloc(sizeof(CacheType));
            if (t == 0)
                ASSERT_AT(g_strNodeC, g_strCProjxCodeSimMemSyscacheCP, 0x37c);
            t->release = 0;
            Str_CopyN(t->name, Crt_StrUpper(tok), 8);
        }
        tok = Str_NextToken_100fd560(0, g_textListBlanksB);
        if (tok == 0) {
            if (t != 0)
                Heap_FreeBlock((void *)t);
            continue;
        }
        old = fresh ? 0 : (uint32_t)t->buckets;
        t->buckets = (int32_t)Crt_AToI(tok);
        if (t->buckets == -1)
            t->buckets = 0x400;
        if ((uint32_t)t->buckets == 0) {
            /* Fix: 1.2 keeps the type with no slot table (+0x10 = 0), but filing or
             * finding a file of it divides by the size 0 (1.0's own CACHE.INI has "tex 0 0"). The line is left out
             * instead: the type is made with the defaults when its first file is filed (Cache_Add), as for a
             * type the file does not list */
            if (fresh)
                Heap_FreeBlock((void *)t);
            else
                t->buckets = (int32_t)(old);
            continue;
        }
        tok = Str_NextToken_100fd560(0, g_textListBlanksC);
        if (tok == 0) {
            if (t != 0)
                Heap_FreeBlock((void *)t);
            continue;
        }
        t->limit = (uint32_t)Crt_AToI(tok);
        if ((int32_t)t->limit == -1)
            t->limit = 0x100000;
        t->table = Heap_Malloc((uint32_t)t->buckets * (uint32_t)sizeof(t->table[0]));
        if (t->table == 0)
            ASSERT_AT(g_strNodeHashB, g_strCProjxCodeSimMemSyscacheCQ, 0x39a);
        Mem_Fill(t->table, 0, (uint32_t)t->buckets * (uint32_t)sizeof(void *));
        t->purge = PtrArray_Create();
        if (t->purge == 0)
            ASSERT_AT(g_strNodePurgeListB, g_strCProjxCodeSimMemSyscacheCR, 0x3a3);
        t->count = 0;
        t->bytes = 0;
        if (PtrArray_Insert((void *)g_cacheTypes, t, ((int(__cdecl *)(const void *, const void *))Cache_CompareTypes))
            == 0)
            ASSERT_AT(g_strFALSED, g_strCProjxCodeSimMemSyscacheCS, 0x3aa);
    }
    Crt_FClose(f);
}

static const char *const kLoadNames7d5[9] = {g_strWTBC, g_strXELC, g_strWAVC, g_str3DID, g_strMLTC,
                                          g_strTLTC, g_strGDFF, g_strBWDC, g_strSDFF};

/* A whole file into a block of the chosen heap, closed and filed under (name, ext, size): the three file paths of
   Cache_Load (their asserts differ only in the line and texts). */
static void *W25_ReadFile(CrtStream *f, char *name, char *ext, uint32_t *outSize, const char *expr, const char *file,
                          int line)
{
    uint32_t size;
    void *block;

    Crt_FSeek(f, 0, 2);
    size = (uint32_t)Crt_FTell(f);
    Crt_FSeek(f, 0, 0);
    if (g_heapUnpack != 0)
        g_heapCurrent = g_heapUnpack;
    block = W8Y_CALL_100fef30(size);
    if (block == 0)
        ASSERT_AT(expr, file, line);
    g_heapCurrent = g_heapDefault;
    Crt_FRead(block, 1, size, f);
    Crt_FClose((void *)(uintptr_t)f);
    Cache_Add(block, (const uint32_t *)name, ext, size);
    if (outSize != 0)
        *outSize = size;
    g_heapUnpack = 0;
    return block;
}

/* called at the start of every file load when set (the loading animation's tick, W28_AnimPoll) */
void(__cdecl *g_w8yLoadPoll)(void);
/* 1.2's Patch folder first (Sim_Begin sets it, src/launcher/simrun.c) */
int g_w8yPatch;

// FUNCTION: HGSIM 0x100ba7d5
void *__cdecl Cache_Load(char *name, char *ext, uint32_t *outSize)
{
    char small[8];
    char path[0x100];
    uint32_t size;
    void *r;
    CrtStream *f;

    if (g_w8yLoadPoll != 0)
        g_w8yLoadPoll();
    Crt_StrUpper(name);
    Crt_StrUpper(ext);
    pick_heap(ext, kLoadNames7d5);
    r = Cache_Find((uint32_t *)name, ext, &size);
    if (r != 0) {
        if (outSize != 0)
            *outSize = size;
        g_heapUnpack = 0;
        return r;
    }
    g_fileCache.driveLetter = (uint8_t)Lang_ReadLanguageIni();
    Crt_SPrintf(small, g_formatLetterName, ext, (int)(int8_t)g_fileCache.driveLetter);
    if (g_w8yPatch) {
        /* 1.2 (0x100a2bc9): "Patch\name.ext<letter>", then "Patch\name.ext", before the 1.0 files */
        Crt_SPrintf(path, "%s\\%s.%s", "Patch", name, small);
        f = Crt_FOpen(path, g_modeReadBinary);
        if (f != 0)
            return W25_ReadFile(f, name, ext, outSize, (const char *)g_strItem, (const char *)g_strCProjxCodeSimMemSyscacheCT, 0x44f);
        Crt_SPrintf(path, "%s\\%s.%s", "Patch", name, ext);
        f = Crt_FOpen(path, g_modeReadBinaryB);
        if (f != 0)
            return W25_ReadFile(f, name, ext, outSize, (const char *)g_strItemB, (const char *)g_strCProjxCodeSimMemSyscacheCU, 0x479);
    }
    Crt_SPrintf(path, g_formatNameExt, name, small);
    f = Crt_FOpen(path, g_modeReadBinary);
    if (f != 0)
        return W25_ReadFile(f, name, ext, outSize, (const char *)g_strItem, (const char *)g_strCProjxCodeSimMemSyscacheCT, 0x4a4);   /* 1.2 0x100a3105 (1.0: 0x442) */
    Crt_SPrintf(path, g_formatNameExtB, name, ext);
    f = Crt_FOpen(path, g_modeReadBinaryB);
    if (f != 0)
        return W25_ReadFile(f, name, ext, outSize, (const char *)g_strItemB, (const char *)g_strCProjxCodeSimMemSyscacheCU, 0x4ce);   /* 1.2 0x100a324b (1.0: 0x46c) */
    if (g_fileCache.pack != 0) {
        r = Pack_Find(name, ext, &size);
        if (r == 0) {
            g_heapUnpack = 0;
            return 0;
        }
        Cache_Add(r, (const uint32_t *)name, ext, size);
        if (outSize != 0)
            *outSize = size;
        g_heapUnpack = 0;
        return r;
    }
    f = Cache_OpenLoose(name, ext);
    if (f != 0)
        return W25_ReadFile(f, name, ext, outSize, (const char *)g_strItemC, (const char *)g_strCProjxCodeSimMemSyscacheCV, 0x51d);   /* 1.2 0x100a33f7 (1.0: 0x4bb) */
    g_heapUnpack = 0;
    return 0;
}
