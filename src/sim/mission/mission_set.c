#include "../fx/fx_move.h"
#include "../data/chunkhead.h"
#include "../data/missionfile.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../fx/fx_switch.h"
#include "../misc/fns_100d.h"
#include "../fx/gear_next.h"
#include "../render/mat3_mul.h"
#include "../ai/debug_file.h"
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
#include "../ai/ai_defs.h"
#include "../crt/heap_alloc.h"
#include "../fx/palette_load.h"
#include "objective_evaluate.h"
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
#include "../crt/str_compare.h"
#include "../debug/error_system.h"
#include "mission_set.h"


// FUNCTION: HGSIM 0x100da098
int __cdecl Mission_SetData(const struct ChunkHead *data)
{
    if (g_missionNames.block != 0)
        Heap_Free(g_missionNames.block);
    g_missionNames.block = 0;
    g_missionNames.entries = (int32_t)(u32a)(0);
    g_missionNames.at = (int32_t)(u32a)(0);
    g_missionNames.block = (uint8_t *)Heap_AllocZero(data->size);
    if (g_missionNames.block == 0) {
        Error_System(0x3f, (const char *)(0));
        return 0;
    }
    Mem_Move(g_missionNames.block, data, data->size);
    g_missionNames.entries = (int32_t)(u32a)((((const ChunkHead *)(const void *)g_missionNames.block)->size - 8u) / 12u);
    return 1;
}

// FUNCTION: HGSIM 0x100dac0a
int __cdecl Mission_SetSideData(const struct ChunkHead *data)
{
    uint32_t slot = ((const MissionFileSide *)data)->side;
    uint8_t **blocks = g_missionSides.table;
    u32a *counts = ((u32a *)g_missionSides.counts);

    if (blocks[slot] != 0)
        Heap_Free(blocks[slot]);
    blocks[slot] = 0;
    counts[slot] = 0;
    blocks[slot] = (uint8_t *)Heap_AllocZero(data->size);
    if (blocks[slot] == 0) {
        Error_System(0x40, (const char *)(0));
        return 0;
    }
    Mem_Move(blocks[slot], data, data->size);
    counts[slot] = (((const ChunkHead *)(const void *)blocks[slot])->size - 8u) / 0x97u;
    Mission_LoadSide(blocks[slot]);
    return 1;
}
