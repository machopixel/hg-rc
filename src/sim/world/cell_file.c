#include "../hud/pane_draw.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "cell_for.h"
#include "../util/access.h"
#include "../util/util.h"
#include "bits_of.h"
#include "../view/view.h"
#include "cell_insert.h"
#include "../data/world.h"
#include "../data/renderconst.h"
#include "cell_file.h"


/* Puts obj at the front of the list +0x10 of `cell` (prev +0xc, next +0x10), in the original's order. */
static void W8x_LinkFront(MdlPtr obj, CellHead *cell)
{
    if (cell->chain != 0)
        cell->chain->chainPrev = obj;
    obj->chainNext = cell->chain;
    cell->chain = obj;
    obj->chainPrev = CELL_MODEL(cell);
    List_InsertBefore(obj, cell);
}

/* The grid column / row of a coordinate: trunc(trunc((p + offset) / size) + 0.5). */
static int32_t W8x_Cell(uint32_t p, float offset)
{
    int32_t t = Render_Ftol(((double)Float_OfBits(p) + (double)offset) / (double)g_render55562);

    return Render_Ftol((double)t + (double)g_renderHalf);
}

// FUNCTION: HGSIM 0x10089e91
void __cdecl Cell_FileObject(MdlPtr obj)
{
    CellHead *list;
    uint32_t x, y, z;
    int32_t col, row;

    if (g_world.currentCell != &g_world.single || obj == 0)
        return;
    obj->column = 0x270f;
    obj->row = 0x270f;
    if (g_world.gridOn != 0)
        list = Cell_ForObject(obj);
    else
        list = (obj->flags.u16 & 0x1000) ? &g_world.apart : &g_world.single;
    Cell_InsertAfter(obj, list);
    if (obj->at034.s32 == 4)
        obj->flags.u16 = (uint16_t)(obj->flags.u16 | 0x800);
    if (obj->flags.u16 & 0x800)
        return;
    if (g_world.gridOn == 0) {
        W8x_LinkFront(obj, &g_world.single);
        return;
    }
    if (obj->owner != 0) {
        Node_GetPosition(obj->owner, &x, &y, &z);
    } else {
        x = obj->bounds[0].world[0].u32;
        z = obj->bounds[0].world[2].u32;
    }
    col = W8x_Cell(x, g_gridRings.originX);
    row = W8x_Cell(z, g_gridRings.originZ);
    if (col >= 0 && col < 9 && row >= 0 && row < 9)
        W8x_LinkFront(obj, &g_world.cells[col][row].head);
    else {
        /* the cell [g_world.outsideCell], read again at each step like the original does */
        if (g_world.outsideCell->chain != 0)
            (g_world.outsideCell->chain)->chainPrev = obj;
        obj->chainNext = g_world.outsideCell->chain;
        g_world.outsideCell->chain = obj;
        obj->chainPrev = CELL_MODEL(g_world.outsideCell);
        List_InsertBefore(obj, g_world.outsideCell);
    }
}
