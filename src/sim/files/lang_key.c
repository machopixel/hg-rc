#include "../hud/ai_choose.h"
#include "../data/cacheitem.h"
#include "../data/cachetype.h"
#include "../data/sceneobject.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../crt/crt_c.h"
#include "../../platform/plat.h"
#include "../debug/fns.h"
#include "../world/sceneobj_reset.h"
#include "../ai/ai_find.h"
#include "array_binary.h"
#include "ai_partner.h"
#include "../ai/ai_pending.h"
#include "../world/sceneobj_frame.h"
#include "../util/access.h"
#include "../ai/clock_aux.h"
#include "../view/view.h"
#include "../ai/audio_mission.h"
#include "../hud/hudobj_set_2.h"
#include "../ai/game_shutdown.h"
#include "../ai/input_close.h"
#include "../menu/rect_scale.h"
#include "../ai/ai_check.h"
#include "node_set.h"
#include "../world/str_compare.h"
#include "../crt/crt_get_2.h"
#include "cache_compare.h"
#include "../world/keyboard_flush.h"
#include "../data/platform.h"
#include "../data/scene.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/crt9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "../debug/debug_log_2.h"
#include "../debug/error_system.h"
#include "lang_key.h"

#define PTR(v) ((void *)(uintptr_t)HG_NOT_UNIT(v))

/* Lang_KeyAdd (1.0 0x100b65b7, 1.2 0x1009f1d7), a per-key counter, was deleted as dead code. */

/* The bucket chain of the key in the table Array_BinarySearch finds for name (shared by the two lookups below). */
static void *Name_FindEntry(const uint32_t *key, const char *name)
{
    CacheType *table;
    CacheItem *entry;
    int32_t bucket;

    Crt_StrUpper((char *)(key));
    Crt_StrUpper((char *)(name));
    table = (Array_BinarySearch(PTR(g_cacheTypes), (const void *)name, ((ArrayCompareFn)Cache_CompareTypeKey)));
    bucket = (int32_t)(key[0] ^ key[1]) % table->buckets;
    for (entry = CACHE_BUCKET(table, bucket); entry != 0; entry = entry->next) {
        if (Str_CompareN((const char *)PTR(entry), (const char *)key, 8) == 0)
            return entry;
    }
    return 0;
}

// FUNCTION: HGSIM 0x100bb2b0
int __cdecl Name_Release(const uint32_t *key, const char *name)
{
    CacheItem *entry = Name_FindEntry(key, name);

    if (entry == 0)
        return 0;
    entry->uses = entry->uses - 1;
    return 1;
}

