#include "pilot_unpack.h"
#include "../data/design.h"
#include "../world/str_compare.h"
#include "../world/hg_heap.h"
#include "../data/game9.h"
#include "../crt/str_compare.h"

// FUNCTION: HGSIM 0x1005a138
void __cdecl Model_FreeRecord(DesignRecord *record)
{
    if (g_heapModels != 0)
        g_heapCurrent = g_heapModels;
    if (record->items != 0)
        W4u_HeapFree(record->items);
    if (record->parts != 0)
        W4u_HeapFree(record->parts);
    if (record->extra != 0)
        W4u_HeapFree(record->extra);
    W4u_HeapFree((void *)record);
    g_heapCurrent = g_heapDefault;
}

