#include "../../platform/plat.h"
#include "../data/quadnode.h"
#include "../data/slotimage.h"
#include "part_list.h"
#include "../util/access.h"
#include "../sound/mono_clear.h"
#include "str_compare.h"
#include "../net/net_send.h"
#include "../crt/hg_winheap.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "../data/strings10.h"
#include "../crt/str_compare.h"
#include "../debug/mono_clear.h"
static const char g_strNotEnoughMemoryForQuadtrees[36] = "Not enough memory for quadtrees!!!!";  /* Not enough memory for quadtrees!!!! (was 0x10138c44) */

// FUNCTION: HGSIM 0x1003184b
void *__cdecl Grid_NewNode(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f,
                           int count)
{
    QuadNode *block = Hg_HeapAlloc(g_heapCurrent, 1, (uint32_t)count * (uint32_t)sizeof(void *) + (uint32_t)sizeof(QuadNode));
    int i;

    if (block == 0) {
        Mono_PrintText((const char *)g_strNotEnoughMemoryForQuadtrees);
        return block;
    }
    block->bounds[0].u32 = a;
    block->bounds[1].u32 = b;
    block->bounds[2].u32 = c;
    block->bounds[3].u32 = d;
    block->bounds[4].u32 = e;
    block->bounds[5].u32 = f;
    block->count = count;
    for (i = 3; i >= 0; i--)
        block->children[i] = 0;
    if (count > 0)
        Mem_Fill(QUAD_ITEMS(block), 0, (uint32_t)count * (uint32_t)sizeof(void *));
    return block;
}

// FUNCTION: HGSIM 0x10038ccd
void __cdecl Part_ListInit(void)
{
    uint8_t *rec = (uint8_t *)Hg_HeapAlloc(g_heapCurrent, 1, sizeof(SlotImage));

    g_partList.first = (SlotImage *)rec;
    g_partList.list = g_partList.first;
    g_partList.first->key = 0;
    g_partList.first->value = 0;
    g_partList.first->next = 0;
    g_partList.first->prev = 0;
    g_partList.list->key = 0;
    g_partList.list->value = 0;
    g_partList.list->next = 0;
    g_partList.list->prev = 0;
}

// FUNCTION: HGSIM 0x10039202
void __cdecl Part_ListFree(void)
{
    SlotImage *rec = g_partList.list;

    while (rec != 0) {
        SlotImage *next = rec->next;

        Hg_HeapFree(g_heapCurrent, 1, BYTES(rec));
        rec = next;
    }
}

// FUNCTION: HGSIM 0x10039241
void __cdecl Part_ListInitCall(void)
{
    Part_ListInit();
}

// FUNCTION: HGSIM 0x1003924b
void __cdecl Part_ListFreeCall(void)
{
    Part_ListFree();
}
