#include "../gear/obj_tree.h"
#include "../data/modelobject.h"
#include "../render/render_clip_3.h"
#include "../world/collide_nearest.h"
#include "../files/crt_str.h"
#include "../world/bits_of.h"
#include "../crt/hg_winheap.h"
#include "../files/crt_f.h"
#include "../crt/crt_f_2.h"
#include "../world/obj_tree.h"
#include "../data/world.h"
#include "../data/display.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "debug_draw_2.h"
static const float g_render27781 = 27781.0f;  /* (was 0x1012b8fc) */

/* A grid cell's bounding volume. */
static void *CellVolume(int32_t column, int32_t row)
{
    return g_world.cells[column][row].volume;
}

// FUNCTION: HGSIM 0x10089bad
void __cdecl Debug_DrawGrid(void)
{
    int32_t i, j;
    float x, y, z;
    MdlPtr cell;

    if (g_world.gridOn == 0 || g_world.drawMarkers == 0)
        return;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            x = (float)((double)i * (double)g_render55562 - (double)g_gridRings.originX + (double)g_render27781);
            z = (float)((double)j * (double)g_render55562 - (double)g_gridRings.originZ + (double)g_render27781);
            y = (float)Cell_TestPoint(x, g_camera->y, z);
            Render_DrawGroundSquare(x, Bits_OfFloat(y), z, Float_OfBits(0x46d90a00u), 0x1c);
            cell = CellVolume(i, j);
            if (cell != 0) {
                x = cell->bounds[0].world[0].f32;
                y = cell->bounds[0].world[1].f32;
                z = cell->bounds[0].world[2].f32;
                Render_DrawGroundSquare(x, Bits_OfFloat(y), z, Float_OfBits(0x447a0000u), 0x1c);
            }
        }
    }
    i = Render_Ftol((double)Render_Ftol(((double)g_camera->x + (double)g_gridRings.originX) / (double)g_render55562) +
                    (double)g_renderHalf);
    j = Render_Ftol((double)Render_Ftol(((double)g_camera->z + (double)g_gridRings.originZ) / (double)g_render55562) +
                    (double)g_renderHalf);
    /* differs from 1.2: the camera's cell is looked up only inside the 9 x 9 grid; outside it
       the original read past the grid into the data after it */
    cell = (i >= 0 && i < 9 && j >= 0 && j < 9) ? CellVolume(i, j) : 0;
    if (cell != 0) {
        x = cell->bounds[0].world[0].f32;
        y = cell->bounds[0].world[1].f32;
        z = cell->bounds[0].world[2].f32;
        Render_DrawGroundSquare(x, Bits_OfFloat(y), z, Float_OfBits(0x447a0000u), 4);
    } else {
        x = (float)((double)i * (double)g_render55562 - (double)g_gridRings.originX + (double)g_render27781);
        z = (float)((double)j * (double)g_render55562 - (double)g_gridRings.originX + (double)g_render27781);
        y = (float)Cell_TestPoint(x, g_camera->y, z);
    }
    Render_DrawGroundSquare(x, Bits_OfFloat(y), z, Float_OfBits(0x46d90a00u), 4);
    Render_DrawGroundSquare(g_camera->x, Bits_OfFloat(y), g_camera->z, Float_OfBits(0x447a0000u), 0x14);
    Render_DrawGroundSquare(Float_OfBits(0x48f42400u), Bits_OfFloat(y), Float_OfBits(0x48f42400u), Float_OfBits(0x48f42400u),
                 0x14);
}
