#include "../world/look_alloc.h"
#include "../util/access.h"
#include "../gear/heap_alloc.h"
#include "../world/str_compare.h"
#include "../menu/str_c.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/heap_alloc_3.h"
#include "mission_free.h"


// FUNCTION: HGSIM 0x100db351
void __cdecl Mission_FreeBlocks(void)
{
    int i;

    if (g_missionNames.block != 0)
        Heap_FreeRaw(g_missionNames.block);
    g_missionNames.block = 0;
    for (i = 0; i < 0x10; i++) {
        if (g_missionSides.table[i] != 0)
            Heap_FreeRaw(g_missionSides.table[i]);
        g_missionSides.table[i] = 0;
    }
    if (g_missionNames.blockB != 0)
        Heap_FreeRaw(g_missionNames.blockB);
    g_missionNames.blockB = 0;
}
