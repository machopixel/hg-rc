#include "../ai/ai_pending.h"
#include "../data/units.h"
#include "cache_compare.h"
#include "../gear/heap_alloc.h"
#include "../util/access.h"
#include "../mem/mem.h"
#include "../ai/unit_pick.h"
#include "../hud/cache_load.h"
#include "ptrarray_create.h"
#include "../hud/ai_choose.h"
#include "crt_str.h"
#include "../data/pack.h"
#include "../data/texts.h"
#include "../data/strings10.h"
#include "../crt/crt_str_2.h"
#include "cache_free_2.h"
#include "pack_read.h"
#include "pack_setup.h"
static const char g_strRbE[4] = "rb";  /* rb (was 0x1015155c) */
static const char g_strPrj[4] = "prj";  /* prj (was 0x10151558) */
static const char g_strMap[4] = "map";  /* map (was 0x10151554) */

// FUNCTION: HGSIM 0x100ba5d1
void __cdecl Cache_FreeAll(void)
{
    if (g_cacheTypes != 0) {
        Array_Free((void *)(g_cacheTypes), (void(__cdecl *)(void *))Cache_FreeHashTable);
        g_cacheTypes = 0;
    }
    if (g_fileCache.records != 0) {
        Array_Free((void *)(g_fileCache.records), (void(__cdecl *)(void *))Cache_FreeRecord);
        g_fileCache.records = 0;
    }
    if (g_fileCache.pack != 0)
        Pack_Close();
}

// FUNCTION: HGSIM 0x100bcbcf
int __cdecl Pack_OpenArchive(char *path, PackItemHandlerFn value, int byte)
{
    g_pack.language = (uint8_t)byte;
    g_pack.itemHandler = value;
    Path_ReplaceExtension(path, (g_strMap));
    if (Pack_ReadDirectory(path) == 0)
        return 0;
    Path_ReplaceExtension(path, (g_strPrj));
    g_pack.file = Crt_FOpen(path, (g_strRbE));
    if (g_pack.file == 0)
        return 0;
    if (Pack_SetupUnpackers() == 0)
        return 0;
    return 1;
}
