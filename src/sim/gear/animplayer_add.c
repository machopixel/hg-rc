#include "animplayer_add.h"
#include "../data/animplayer.h"
#include "../util/access.h"
#include "heap_alloc.h"
#include "../world/str_compare.h"
#include "../data/views.h"
#include "../data/menu.h"
#include "../crt/heap_alloc_3.h"
#include "../crt/str_compare.h"

// FUNCTION: HGSIM 0x10048112
uint32_t __cdecl AnimPlayer_Add(uint32_t a, uint32_t b, int32_t kind, const int16_t *d)
{
    AnimPlayer *record;
    uint32_t index;

    if (((int32_t)g_animPlayerCount) >= 7)
        return 0xffff;
    if (kind != 1)
        return 0xffff;
    if (d[0] < 1)
        return 0xffff;
    record = (AnimPlayer *)Heap_AllocRaw(sizeof(AnimPlayer));
    if (record == 0)
        return 0xffff;
    Mem_Fill(record, 0, sizeof(AnimPlayer));
    g_animPlayers[g_animPlayerCount] = record;
    record->state = 0;
    record->start = 0;
    record->flags = a;
    record->frameTime = (int32_t)b;
    record->item = (uint32_t)(int32_t)d[0];
    index = g_animPlayerCount;
    g_animPlayerCount = index + 1;
    return index;
}
