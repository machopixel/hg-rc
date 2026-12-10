#include "cell_relink.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../ai/ai_fp.h"
#include "../util/util.h"
#include "cell_insert.h"
#include "../data/world.h"
#include "../data/renderconst.h"
#include "../platform/drivers.h"
#include "../data/display.h"

/* trunc(trunc((v + bias) / cell) + 0.5), the grid index along one axis. */
static int32_t GridIndex(float v, float bias)
{
    int32_t cells = Render_Ftol(((double)v + (double)bias) / (double)g_render55562);

    return Render_Ftol((double)cells + (double)g_renderHalf);
}

// FUNCTION: HGSIM 0x10088775
void *__cdecl World_CellAt(float x, float z)
{
    int32_t column = GridIndex(x, g_gridRings.originX);
    int32_t row = GridIndex(z, g_gridRings.originZ);

    if (column >= 0 && column < 9 && row >= 0 && row < 9)
        return g_world.cells[column][row].head.entry;
    return g_world.outsideCell;
}

// FUNCTION: HGSIM 0x1008a46e
void __cdecl Cell_RelinkMoved(MdlPtr obj)
{
    uint32_t x, y, z;
    int32_t column, row;

    if (obj == 0)
        return;
    if ((obj->flags.u16 & 0x1000) == 0 || (obj->flags2 & 0xf0) == 0x70)
        return;
    obj->flags.u16 = (uint16_t)(obj->flags.u16 & 0xefff);
    if (obj->cellPrev == 0)
        return;
    Cell_UnlinkNode(obj);
    if (g_world.gridOn == 0) {
        Cell_InsertAfter(obj, &g_world.single);
        return;
    }
    Node_GetPosition(obj->owner, &x, &y, &z);
    {
        column = GridIndex(*(f32a *)&x, g_gridRings.originX);
        row = GridIndex(*(f32a *)&z, g_gridRings.originZ);
    }
    if (column < 0 || column >= 9 || row < 0 || row >= 9) {
        obj->column = 0x270f;
        obj->row = 0x270f;
        Cell_InsertAfter(obj, &g_world.outside);
    } else {
        obj->column = column;
        obj->row = row;
        Cell_InsertAfter(obj, &g_world.cells[column][row].head);
    }
}
