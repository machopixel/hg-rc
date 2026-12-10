#include "plane_from.h"
#include "../data/pathrecord.h"
#include "../data/worldchunk.h"
#include "../ai/ai_defs.h"
#include "../hud/render_submit.h"
#include "../world/str_compare.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"

// FUNCTION: HGSIM 0x100dacf9
int __cdecl World_AddPlanePacket(const void *packet)
{
    const WcPath *chunk = WCHUNK(packet, const WcPath);
    int32_t count = (int32_t)((chunk->head.size - 0x48u) / 0x1cu);
    int32_t slot, j;
    PathRecord *base;

    if (g_packetSlot >= 0x40 || count > 0x40)
        return 0;
    slot = g_packetSlot;
    g_packetSlot = (int32_t)(u32a)((uint32_t)slot + 1u);
    base = PATH_AT(slot);
    base->count = count;
    Str_CopyN(base->name, chunk->name, 0x40);
    for (j = 0; j < count; j++) {
        const WcPathKey *src = WC_PATH_KEY(chunk, j);
        PathPoint *dst = &base->points[j];

        dst->pos[0] = (float)src->pos[0];
        dst->pos[1] = (float)src->pos[1];
        dst->pos[2] = (float)src->pos[2];
        dst->pitch = (float)src->angle[0];
        dst->heading = (float)src->angle[1];
        dst->roll = (float)src->angle[2];
        dst->ticks.u32 = src->ticks;
    }
    return 1;
}

