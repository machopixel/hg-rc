#include "../fx/fx_move.h"
#include "../data/chunkhead.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../fx/fx_switch.h"
#include "../misc/fns_100d.h"
#include "../fx/gear_next.h"
#include "../render/mat3_mul.h"
#include "debug_file.h"
#include "../world/hud_shake.h"
#include "../fx/vec_length.h"
#include "../fx/fade_new.h"
#include "../fx/fx_new.h"
#include "../gear/camera_set.h"
#include "../fx/node_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "../world/str_compare.h"
#include "../util/util.h"
#include "ai_defs.h"
#include "../crt/heap_alloc.h"
#include "../fx/palette_load.h"
#include "../mission/objective_evaluate.h"
#include "../world/node_set_3.h"
#include "../hud/cache_load.h"
#include "../world/keyboard_flush.h"
#include "../data/groups.h"
#include "../data/effects.h"
#include "../data/weapons.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../data/consts10.h"
#include "../data/records10.h"
#include "group_set_3.h"


// FUNCTION: HGSIM 0x100db0ee
void __cdecl Group_SetRecords(const struct ChunkHead *data)
{
    int32_t count = (int32_t)((data->size - 8u) / 0x18u);
    int32_t i;

    for (i = 0; i < count; i++) {
        const SideChunkEntry *entry = &CHUNK_ENTRIES(data, SideChunkEntry)[i];
        Group *record = &g_groups[i];

        record->force = entry->force;
        record->notLocal = entry->notLocal;
        ((u32a *)g_groupBook.words)[entry->force] = entry->notLocal;
        if (i == (int32_t)g_ownSide && g_cmdOwnSide != 0)
            Group_FindName(i, g_cmdOwnSide);
        else if (i != (int32_t)g_ownSide && g_cmdOtherSide != 0)
            Group_FindName(i, g_cmdOtherSide);
        else
            Group_FindName(i, entry->name);
        record->unused10 = 0;
    }
}
