#include "../hud/camera_pop.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../util/access.h"
#include "cell_insert.h"
#include "../sound/obj_free.h"
#include "../data/world.h"
#include "cell_move.h"
#include "obj_free.h"


// FUNCTION: HGSIM 0x10088986
void __cdecl Cell_RelinkTree(NodePtr node)
{
    NodePtr child;

    if (node == 0 || g_world.gridOn == 0)
        return;
    if (node->object != 0) {
        Cell_UnlinkNode(node->object);
        Cell_InsertAfter(node->object, &g_world.outside);
        node->object->column = 9999;
        node->object->row = 9999;
    }
    for (child = node->firstChild; child != 0; child = child->next)
        Cell_RelinkTree(child);
}

// FUNCTION: HGSIM 0x10088b24
void __cdecl Cell_MoveObject(NodePtr node, int32_t row, int32_t col)
{
    NodePtr child;

    if (node == 0 || g_world.gridOn == 0)
        return;
    if (node->object == 0)
        return;
    Cell_UnlinkNode(node->object);
    Cell_InsertAfter(node->object,
                 &g_world.cells[row][col].head);
    node->object->column = row;      /* (the parameter named row is the first index) */
    node->object->row = col;
    for (child = node->firstChild; child != 0; child = child->next) {
        MdlPtr obj = child->object;

        if (obj == 0)
            continue;
        if ((child->object->flags.u16 & 0x1000) != 0 && (child->object->flags2 & 0xf0) == 0x70)
            continue;
        Cell_MoveObject(child, row, col);
    }
}

/* Frees the objects of the list whose head is the dword at `head` until the head stays in place. */
static void FreeCellList(void **head)
{
    int stuck = 0;

    while (*head != 0 && stuck == 0) {
        void *obj = *head;

        Cell_Remove(MDLPTR(obj));
        stuck = obj == *head;
        Obj_FreeBlocks(MDLPTR(obj));
    }
}

// FUNCTION: HGSIM 0x1008a5e3
void __cdecl World_FreeCells(void)
{
    int32_t row, col;

    if (g_world.gridOn != 0) {
        for (row = 0; row < 9; row++)
            for (col = 0; col < 9; col++)
                FreeCellList(&g_world.cells[row][col].head.objects);
        FreeCellList(&g_world.outside.objects);
    } else if (g_world.currentCell == &g_world.single) {
        FreeCellList(&g_world.single.objects);
    }
    if (g_world.currentCell == &g_world.single) {
        FreeCellList(&g_world.apart.objects);
        FreeCellList(&g_world.last.objects);
        FreeCellList(&g_world.extra.objects);
    }
}
