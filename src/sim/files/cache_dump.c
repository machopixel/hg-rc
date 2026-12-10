#include "../world/cache_dump.h"
#include "../data/resnode.h"
#include "../data/crtstream.h"
#include "../hud/hudobj_set.h"
#include "res_collect.h"
#include "../world/collide_segment.h"
#include "../net/hud_save.h"
#include "../fx/node_set.h"
#include "node_set.h"
#include "crt_str.h"
#include "../crt/crt_f.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "crt_f.h"
#include "../render/archive_item.h"
#include "../data/menu.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/strings10.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../debug/debug_log_2.h"
#include "archive_item_2.h"
#include "cache_dump.h"
#include "file_write.h"
#include "res_build.h"
#include "res_unlink.h"
#include "../hud/hud_save.h"
static const char g_textPurgeList[40] = "\nPurge list\n-----------------------\n";  /* "\nPurge list\n-----------------------\n" (was 0x101350cc) */
static const char g_textCacheTable[40] = "Cache table\n-----------------------\n";  /* "Cache table\n-----------------------\n" (was 0x1013507c) */
static const char g_modeCacheDebugLog[4] = "w";  /* "w" (was 0x10135078) */
static const char g_formatCacheDebugLog[16] = "dbugcch%d.log";  /* "dbugcch%d.log" (was 0x10135068) */
static const char g_strMemoryRunningLow2StrangeThingsMayHappen[52] = "Memory running low (2) -- strange things may happen";  /* Memory running low (2) -- strange things may happe (was 0x10135204) */
static const char g_strMemoryRunningLow1StrangeThingsMayHappen[52] = "Memory running low (1) -- strange things may happen";  /* Memory running low (1) -- strange things may happe (was 0x10135238) */
static const char g_strIDFmt5dTypeFmt4sLockFmtDSizeFmt7dB[40] = "ID=%5d  Type=%4s  Lock=%d  Size=%7d\n";  /* ID=%5d  Type=%4s  Lock=%d  Size=%7d\n (was 0x101350f4) */
static const char g_strIDFmt5dTypeFmt4sLockFmtDSizeFmt7d[40] = "ID=%5d  Type=%4s  Lock=%d  Size=%7d\n";  /* ID=%5d  Type=%4s  Lock=%d  Size=%7d\n (was 0x101350a4) */
static const char g_strCACHEFULLNothingToPurge[36] = "CACHE FULL!!! Nothing to purge...";  /* CACHE FULL!!! Nothing to purge... (was 0x101351e0) */

/* One line of the cache dump: id (word +0), type (dword +4 as 4 characters), lock (word +2), HeapSize. */
static void W8u_DumpNode(void *f, const void *format, ResNode *node, char *type)
{
    uint32_t size;

    *(u32a *)type = node->type;
    size = Hg_HeapSize(g_heapCurrent, 1, node);
    Crt_FPrintf(f, ((const char *)(format)), (uint32_t)node->id, type, (int)node->lock.s16, size);
}

// FUNCTION: HGSIM 0x1002812f
void __cdecl Cache_DumpLog(void)
{
    char name[0x64];
    char type[5];
    uint32_t n = g_resItems.hashLogCount;
    CrtStream *f;
    ResNode *node;
    int i;

    g_resItems.hashLogCount = n + 1;
    Crt_SPrintf(name, g_formatCacheDebugLog, n);                 /* "dbugcch%d.log" */
    f = Crt_FOpen(name, g_modeCacheDebugLog);                     /* "w" */
    type[4] = 0;
    Crt_FPrintf(f, g_textCacheTable);                            /* "Cache table\n..." */
    for (i = 0; i < RES_BUCKETS; i++)
        for (node = RES_CHAIN(i); node != 0; node = node->hashNext)
            W8u_DumpNode(f, (const void *)g_strIDFmt5dTypeFmt4sLockFmtDSizeFmt7d, node, type);
    Crt_FPrintf(f, g_textPurgeList);                            /* "\nPurge list\n..." */
    for (node = g_resItems.first; node != 0; node = node->lruNext)
        W8u_DumpNode(f, (const void *)g_strIDFmt5dTypeFmt4sLockFmtDSizeFmt7dB, node, type);
    Crt_FClose(f);
}

/* The two "memory low" / "cache full" messages: Hud_ShowMessage(text, [0x109b98c0], 0x712, 100). */
static void W8u_CacheMessage(const void *text)
{
    Hud_ShowMessage(((const char *)(text)), g_statusText, 0x712, 100);
}

// FUNCTION: HGSIM 0x100282d4
void *__cdecl Cache_UseItem(uint32_t a, int key, const void *name)
{
    ResNode *node;
    ResNode *block;
    int size;
    int32_t slot;
    const int8_t *n = (const int8_t *)name;

    Debug_LogNone();     /* the original passes ("Calling UseItem, please convert...", 0x1b7, "...CACHE.C") */
    if (key < 0)
        return 0;
    node = Res_Find(key, name);
    if (node != 0) {
        Res_Unlink(node);
        return RES_ITEM(node);
    }
    if (((s32a)g_resItems.count) >= 1000) {
        if (g_resItems.first != 0) {
            Res_FreeNode(g_resItems.first);
        } else {
            W8u_CacheMessage(g_monoPresent != 0 ? (const void *)g_strCACHEFULLNothingToPurge : (const void *)g_strMemoryRunningLow2StrangeThingsMayHappen);
            return 0;
        }
    }
    size = Archive_FindItem((int)a, name, key);
    if (size <= 0)
        return 0;
    for (;;) {
        block = Hg_HeapAlloc(g_heapCurrent, 1, (uint32_t)size + (uint32_t)sizeof(ResNode));
        if (block != 0)
            break;
        if (g_resItems.first == 0) {
            W8u_CacheMessage((const void *)g_strMemoryRunningLow1StrangeThingsMayHappen);
            return 0;
        }
        Res_FreeNode(g_resItems.first);
    }
    if (Archive_Read(a, (const char *)((void *)name), (uint32_t)key & 0xffff, RES_ITEM(block)) == -1)
        return 0;
    slot = (int32_t)((uint32_t)key + (uint32_t)n[0] + (uint32_t)n[1] + (uint32_t)n[2] + (uint32_t)n[3]) % RES_BUCKETS;
    block->hashNext = RES_CHAIN(slot);
    RES_CHAIN(slot) = block;
    block->lock.u16 = 1;
    block->id = (uint16_t)key;
    block->type = U32(name, 0);
    block->lruNext = 0;
    block->lruPrev = 0;
    g_resItems.count = g_resItems.count + 1;
    return RES_ITEM(block);
}
