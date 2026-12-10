#include "../hud/cell_for.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../hud/camera_pop.h"
#include "../util/access.h"
#include "bits_of.h"
#include "../util/util.h"
#include "../hud/gfx_draw.h"
#include "../data/world.h"
#include "../data/hud.h"
#include "../data/renderconst.h"
#include "cell_for.h"
#include "cell_move.h"

/* trunc(trunc((v + origin) / [0x1012b8e0]) + [0x1012b8e4]): the grid index of a coordinate. */
static int32_t CellIndex(uint32_t v, float origin)
{
    int32_t t = Render_Ftol(((double)Float_OfBits(v) + (double)origin) / (double)g_render55562);

    return Render_Ftol((double)t + (double)g_renderHalf);
}

// FUNCTION: HGSIM 0x10088a2d
void __cdecl Cell_ForSceneObject(MdlPtr obj)
{
    uint32_t x, y, z;
    int32_t column, row;

    if (obj == 0 || g_world.gridOn == 0 || (obj->flags.u16 & 0x1000) != 0)
        return;
    Node_GetPosition(obj->owner, &x, &y, &z);
    column = CellIndex(x, g_gridRings.originX);
    row = CellIndex(z, g_gridRings.originZ);
    if (column == obj->column && row == obj->row)
        return;
    if (column >= 0 && column < 9 && row >= 0 && row < 9)
        Cell_MoveObject(obj->owner, column, row);
    else
        Cell_RelinkTree(obj->owner);
}
