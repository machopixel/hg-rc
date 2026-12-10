#include "grid_free.h"
#include "../data/grid.h"
#include "../data/slotimage.h"
#include "../../platform/plat.h"
#include "../debug/mono_clear.h"
#include "hg_heap.h"
#include "../data/view9.h"
#include "../gear/gear_load_2.h"
#include "../util/list_free.h"

// FUNCTION: HGSIM 0x10030150
ModelGridItem *__cdecl ListNode_Alloc(void)
{
    return W4u_HeapAlloc(sizeof(ModelGridItem));
}

// FUNCTION: HGSIM 0x1003058f
ModelGrid *__cdecl Grid_New(void)
{
    ModelGrid *block = W4u_HeapAlloc(sizeof(ModelGrid));

    if (block != 0) {
        block->bounds[4].u32 = 0x7f7fc99e;
        block->bounds[2].u32 = 0x7f7fc99e;
        block->bounds[0].u32 = 0x7f7fc99e;
        block->bounds[5].u32 = 0xff7fc99e;
        block->bounds[3].u32 = 0xff7fc99e;
        block->bounds[1].u32 = 0xff7fc99e;
    }
    return block;
}

// FUNCTION: HGSIM 0x100305f8
void __cdecl Grid_Free(ModelGrid *owner)
{
    int row;
    int col;

    if (owner == 0)
        return;
    for (row = 0; row < 7; row++) {
        for (col = 0; col < 7; col++)
            List_FreeNodes(&owner->cells[row][col]);
    }
    W4u_HeapFree((void *)owner);
}

// FUNCTION: HGSIM 0x1003913b
void __cdecl Part_ListFind(NodePtr key, GearPtr other)
{
    SlotImage *rec = g_partList.list;

    while (rec != 0) {
        if (rec->key == key) {
            if (rec->next != 0)
                (rec->next)->prev = rec->prev;
            else
                g_partList.first = rec->prev;
            if (rec->prev != 0)
                (rec->prev)->next = rec->next;
            else
                g_partList.list = rec->next;
            Gear_LoadSlotImage(other, rec);
            W4u_HeapFree(rec);
            return;
        }
        rec = rec->next;
    }
}
