#include "../world/obj_bounds.h"
#include "../data/chunkhead.h"
#include "../data/resstream.h"
#include "../data/resnode.h"
#include "../data/targetrecord.h"
#include "../data/hudobject.h"
#include "../data/units.h"
#include "../ai/gearcalls.h"
#include "../util/hudobj_init.h"
#include "../fx/shot_unwatch.h"
#include "../ai/unit_alloc.h"
#include "../weapon/obj_box.h"
#include "../misc/fx_spawn.h"
#include "../weapon/cache_use.h"
#include "../world/obj_ray.h"
#include "../gear/animplayer_release.h"
#include "../world/light_free.h"
#include "../fx/vec_length.h"
#include "../world/node_world.h"
#include "../world/node_set_2.h"
#include "../world/sceneobj_all.h"
#include "../world/str_compare.h"
#include "../util/util.h"
#include "../util/x87_less.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../world/bits_of.h"
#include "../weapon/blast_damage.h"
#include "../weapon/shot_add.h"
#include "../world/collide_segment.h"
#include "../ai/unit_clear.h"
#include "../view/view_reset.h"
#include "../world/node_set_3.h"
#include "../world/keyboard_flush.h"
#include "../fx/palette_load.h"
#include "../data/effects.h"
#include "../data/shots.h"
#include "../data/debris.h"
#include "../data/input.h"
#include "../data/netgame.h"
#include "../hud/hudobj.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../debug/error_system.h"
#include "res_build.h"
#include "res_stream.h"
static const char g_chunkFmtFmtSIDFmtDB[12] = "%s ID %d";  /* %s ID %d (was 0x10134fd8) */

// FUNCTION: HGSIM 0x100279f1
void *__cdecl Res_StreamNextBlock(ResStream *obj)
{
    const ChunkHead *block = (const ChunkHead *)(const void *)obj->cursor;   /* the file's bytes, read as a chunk's head */
    uint32_t length = block->tag == g_worldChunks.tags[0] ? 0xc : block->size;
    uint8_t *next = obj->cursor + length;
    const ChunkHead *head = (const ChunkHead *)(const void *)next;

    if ((int32_t)(next - obj->base) >= (int32_t)obj->size)
        return 0;
    if ((int32_t)head->size <= obj->limit && head->size >= 8) {
        obj->cursor = next;
        return next;
    }
    Error_System(0x2c, (const char *)((g_chunkFmtFmtSIDFmtDB)), obj->name, obj->id, 0);
    return 0;
}

// FUNCTION: HGSIM 0x10027e6a
void __cdecl Res_FreeAll(void)
{
    int i;

    if (g_resItems.hashChains == 0)
        return;
    for (i = 0; i < RES_BUCKETS; i++) {
        ResNode *node = RES_CHAIN(i);

        while (node != 0) {
            void *next = node->hashNext;

            Res_FreeNode(node);
            node = next;
        }
    }
    g_resItems.count = 0;
    g_resItems.first = 0;
    g_resItems.last = 0;
    Hg_HeapFree(g_heapCurrent, 1, g_resItems.hashChains);
}
