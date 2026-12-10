#include "cell_insert.h"
#include "../view/view.h"
#include "../util/access.h"
#include "../data/world.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"

/* Pointers are stored as 32-bit values in the DLL's data. */
#define SPARE_CELL (&g_world.apart)
#define OTHER_CELL (&g_world.single)

// FUNCTION: HGSIM 0x10088d74
void __cdecl ObjList2_InsertAfter(MdlPtr node, CellHead *after)
{
    NodePtr owner;

    if (node == 0 || after == 0 || node->list2Next != 0 || node->list2Prev != 0)
        return;
    owner = node->owner;
    if (owner != 0 && owner->parent != 0)
        return;
    if (after->link20 != 0)
        after->link20->list2Prev = node;
    node->list2Next = after->link20;
    after->link20 = node;
    node->list2Prev = CELL_MODEL(after);
}

// FUNCTION: HGSIM 0x10088de6
void __cdecl ObjList2_Unlink(MdlPtr node)
{
    if (node == 0)
        return;
    if (node->list2Next != 0)
        (node->list2Next)->list2Prev = node->list2Prev;
    if (node->list2Prev != 0)
        (node->list2Prev)->list2Next = node->list2Next;
    node->list2Prev = 0;
    node->list2Next = 0;
}

// FUNCTION: HGSIM 0x1008a871
void __cdecl Cell_UnlinkNode(MdlPtr node)
{
    if (node->cellNext != 0)
        (node->cellNext)->cellPrev = node->cellPrev;
    if (node->cellPrev != 0)
        (node->cellPrev)->cellNext = node->cellNext;
    node->cellPrev = 0;
    node->cellNext = 0;
    if (g_world.gridOn != 0) {
        node->column = 9999;
        node->row = 9999;
    }
    ObjList2_Unlink(node);
    ObjList_Unlink(node);
}

// FUNCTION: HGSIM 0x1008a8f5
void __cdecl Cell_InsertAfter(MdlPtr node, CellHead *anchor)
{
    if (anchor->objects != 0)
        anchor->objects->cellPrev = node;
    node->cellNext = anchor->objects;
    anchor->objects = node;
    node->cellPrev = CELL_MODEL(anchor);
    ObjList2_InsertAfter(node, anchor);
    List_InsertBefore(node, anchor);
}

// FUNCTION: HGSIM 0x1008a14f
void __cdecl Cell_InsertExtra(MdlPtr node)
{
    if (node != 0)
        Cell_InsertAfter(node, &g_world.extra);
}

// FUNCTION: HGSIM 0x1008a16d
void __cdecl Cell_Remove(MdlPtr node)
{
    if (node == 0 || (void *)node == (void *)g_world.currentCell || (void *)node == (void *)SPARE_CELL)
        return;
    Cell_UnlinkNode(node);
    if (node->chainNext != 0)
        (node->chainNext)->chainPrev = node->chainPrev;
    if (node->chainPrev != 0)
        (node->chainPrev)->chainNext = node->chainNext;
    node->chainPrev = 0;
    node->chainNext = 0;
    ObjList_Unlink(node);
}

// FUNCTION: HGSIM 0x1008a1ea
void __cdecl Cell_MoveToLast(MdlPtr node)
{
    if (g_world.currentCell != OTHER_CELL || node == 0)
        return;
    Cell_UnlinkNode(node);
    Cell_InsertAfter(node, &g_world.last);
}

// FUNCTION: HGSIM 0x1008a40a
void __cdecl Cell_Unlink(MdlPtr node)
{
    if (node == 0 || (node->flags.u16 & 0x1000) != 0)
        return;
    ObjList_Unlink(node);
    node->flags.u16 = (uint16_t)(node->flags.u16 | 0x1000);
    if (node->cellPrev == 0)
        return;
    Cell_UnlinkNode(node);
    Cell_InsertAfter(node, &g_world.apart);
}
