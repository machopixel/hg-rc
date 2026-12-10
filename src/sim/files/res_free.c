#include "../world/obj_floor.h"
#include "../data/resstream.h"
#include "../world/bits_of.h"
#include "res_collect.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../world/cache_release.h"
#include "../ai/unit_pick.h"
#include "../world/collide_segment.h"
#include "../misc/plugin_load.h"
#include "../ai/entry_collect.h"
#include "../data/radio.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "cache_release.h"
#include "res_build.h"
#include "res_free.h"

// FUNCTION: HGSIM 0x10027a8f
void __cdecl Res_FreeData(ResStream *p)
{
    if (p != 0) {
        if (p->cached == 0)
            Hg_HeapFree(g_heapCurrent, 1, (void *)(uintptr_t)p->base);
        else
            Cache_Release(p->name, (char *)FILE_EXT(FX_BWD));
    }
}

