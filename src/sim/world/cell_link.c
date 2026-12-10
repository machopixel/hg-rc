#include "fns.h"
#include "../util/access.h"
#include "../view/view.h"
#include "../data/world.h"
#include "../data/modelobject.h"


// FUNCTION: HGSIM 0x1008a220
void __cdecl Cell_RelinkFlagged(MdlPtr obj)
{
    CellHead *cell;

    if (obj == 0)
        return;
    if ((obj->flags.u16 & 0x800) == 0 || obj->at034.s32 == 4)
        return;
    obj->flags.u16 &= 0xf7ff;
    if (obj->cellPrev == 0)
        return;
    if (g_world.currentCell == 0)
        return;
    if (g_world.gridOn != 0) {
        int32_t x = obj->column;
        int32_t y = obj->row;

        if (x >= 0 && x < 9 && y >= 0 && y < 9)
            cell = &g_world.cells[x][y].head;
        else
            cell = &g_world.outside;
    } else {
        cell = g_world.currentCell;
    }
    if (cell->chain != 0)
        cell->chain->chainPrev = obj;
    obj->chainNext = cell->chain;
    cell->chain = obj;
    obj->chainPrev = CELL_MODEL(cell);
    List_InsertBefore(obj, cell);
}
