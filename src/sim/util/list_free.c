#include "../world/grid_free.h"
#include "../data/grid.h"
#include "../../platform/plat.h"
#include "../debug/mono_clear.h"
#include "../world/hg_heap.h"
#include "../data/view9.h"
#include "../gear/gear_load_2.h"
#include "list_free.h"

// FUNCTION: HGSIM 0x10030175
void __cdecl List_FreeNodes(ModelGridCell *owner)
{
    ModelGridItem *node;
    ModelGridItem *next;

    if (owner == 0 || owner->items == 0)
        return;
    node = owner->items;
    while (node != 0) {
        next = node->next;
        W4u_HeapFree(node);
        node = next;
    }
    owner->items = 0;
}

// FUNCTION: HGSIM 0x100301cc
void *__cdecl List_PushFront(ModelGridCell *owner, void *value)
{
    ModelGridItem *node = 0;

    if (owner == 0 || value == 0)
        return 0;
    node = ListNode_Alloc();
    if (node != 0) {
        node->value = value;
        node->next = owner->items;
        owner->items = node;
        owner->count = owner->count + 1;
    }
    return node;
}
