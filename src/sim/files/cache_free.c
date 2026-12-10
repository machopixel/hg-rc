#include "ptrarray_create.h"
#include "../data/cacheitem.h"
#include "../data/cachewhere.h"
#include "../data/ptrarray.h"
#include "../data/sceneobject.h"
#include "../world/sceneobj_reset.h"
#include "../gear/model_alloc.h"
#include "../hud/ai_choose.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../ai/clock_aux.h"
#include "res_collect.h"
#include "../world/obj_bounds.h"
#include "../world/part_list.h"
#include "../ai/game_shutdown.h"
#include "../ai/input_close.h"
#include "input_free.h"
#include "mem_move30.h"
#include "../world/hud_shake.h"
#include "../world/node_set_3.h"
#include "../world/look_alloc.h"
#include "../world/str_compare.h"
#include "crt_str.h"
#include "../crt/crt_c.h"
#include "../mem/mem.h"
#include "../crt/hg_rest.h"
#include "crt_f.h"
#include "../hud/hud_draw_8.h"
#include "../hud/cache_load.h"
#include "../world/cache_dump.h"
#include "../data/pack.h"
#include "../data/texts.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/records9.h"
#include "../data/strings9.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "cache_dump.h"
#include "pack_unload.h"
static const char g_cacheFmtRbB[4] = "rb";  /* rb (was 0x101511dc) */
static const char g_cacheFmtRb[4] = "rb";  /* rb (was 0x101511cc) */
static const char g_cacheFmtFmtSFmtSFmtSFmtC[12] = "%s\\%s.%s%c";  /* %s\\%s.%s%c (was 0x101511c0) */
static const char g_cacheFmtFmtSFmtSFmtS[12] = "%s\\%s.%s";  /* %s\\%s.%s (was 0x101511d0) */
static const char g_assertObj[4] = "obj";  /* obj (was 0x10150cdc) */
static const char g_assertCProjxCodeSimMemSyscacheC[24] = "C:\\hg\\Mem\\syscache.c";  /* C:\\projx\\Code\\sim\\Mem\\syscache.c (was 0x10150cb8) */

// FUNCTION: HGSIM 0x100b9675
void __cdecl Cache_FreeObject(CacheItem *obj, CacheReleaseFn fn)
{
    if (obj == 0)
        Crt_Assert((g_assertObj), (g_assertCProjxCodeSimMemSyscacheC), 0xd5);   /* 1.2 0x100a1a61 (1.0: 0xd3) */
    if (obj->data != 0) {
        if (fn != 0)
            fn(obj->data);
        else if (g_heapUnpack != 0)
            g_heapCurrent = g_heapUnpack;
        if (obj->data != 0)
            Heap_FreeBlock(obj->data);
        g_heapCurrent = g_heapDefault;
    }
    if (obj != 0)
        Heap_FreeBlock((void *)obj);
}

// FUNCTION: HGSIM 0x100bae0a
CrtStream *__cdecl Cache_OpenLoose(const char *name, const char *ext)
{
    char path[0x104];
    CacheWhere *rec;
    int i;

    if (g_fileCache.records == 0)
        return 0;
    rec = Cache_FindName(g_fileCache.records, ext);
    if (rec == 0)
        return 0;
    for (i = 0; i < (rec->dirs)->count; i++) {
        const char *dir = (const char *)PARR_ITEM(rec->dirs, i);
        CrtStream *stream;

        Crt_SPrintf(path, (g_cacheFmtFmtSFmtSFmtSFmtC), dir, name, ext, (int)(int8_t)g_fileCache.driveLetter);
        stream = Crt_FOpen(path, (g_cacheFmtRb));
        if (stream != 0)
            return stream;
        Crt_SPrintf(path, (g_cacheFmtFmtSFmtSFmtS), dir, name, ext);
        stream = Crt_FOpen(path, (g_cacheFmtRbB));
        if (stream != 0)
            return stream;
    }
    return 0;
}

// FUNCTION: HGSIM 0x100bd134
void __cdecl Pack_Close(void)
{
    if (g_pack.types != 0) {
        Array_Free(g_pack.types, Pack_FreeType);
        g_pack.types = 0;
    }
    if (g_pack.groups != 0) {
        Heap_FreeBlock((void *)(uintptr_t)(g_pack.groups));
        g_pack.groups = 0;
    }
    if (g_pack.file != 0)
        Crt_FClose((void *)(g_pack.file));
    Pack_UnloadUnpackers();
}

// FUNCTION: HGSIM 0x100bd1f3
void __cdecl Pack_FreeType(void *obj)
{
    PackTypeList *list = obj;

    if (list->entries != 0) {
        Array_Free(list->entries, 0);
        list->entries = 0;
    }
    if (obj != 0)
        Heap_FreeBlock((void *)obj);
}
