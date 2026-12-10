#include "../ai/ai_state_2.h"
#include "../data/tararchive.h"
#include "../data/crtstream.h"
#include "../data/units.h"
#include "../ai/target_node.h"
#include "../hud/hudobj_replay.h"
#include "../ai/ai_entry.h"
#include "../world/obj_ray.h"
#include "../misc/fns_1004.h"
#include "../net/hud_save.h"
#include "../hud/ai_choose.h"
#include "../world/str_compare.h"
#include "../crt/crt_f.h"
#include "../crt/crt_str_2.h"
#include "../util/util.h"
#include "../crt/crt_f_2.h"
#include "../world/matrix_to.h"
#include "../hud/hud_draw_9.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw.h"
#include "../data/pool.h"
#include "../data/readout.h"
#include "../data/renderstate.h"
#include "../hud/hudobj.h"
#include "../data/texts.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/strings9.h"
#include "tar_read.h"
#include "tar_read_2.h"

// FUNCTION: HGSIM 0x100c6cf5
void __cdecl Tar_ReadIndex(TarArchive *idx)
{
    uint32_t gnu;
    TarEntry *entry;
    int32_t pad;

    for (;;) {
        if (Crt_FRead(g_tarBlockAt, 1, 0x200, (idx->file)) !=
            0x200)
            return;
        Tar_ReadHeader((const char *)g_tarBlockAt, &g_tarStat, &gnu);
        if (g_tarStat.size == 0)
            return;
        if (idx->count >= 100)
            return;
        entry = &idx->entries[idx->count];
        idx->count += 1;
        entry->size = g_tarStat.size;
        entry->offset = (uint32_t)Crt_FTell((void *)(uintptr_t)idx->file);
        entry->name = Crt_StrDup((const char *)g_tarBlockAt);
        if (entry->name == 0)
            return;
        Crt_FSeek((idx->file), (int32_t)g_tarStat.size, 1);
        pad = 0x200 - (int32_t)g_tarStat.size % 512;
        if (pad == 0x200)
            pad = 0;
        Crt_FSeek((idx->file), pad, 1);
    }
}
