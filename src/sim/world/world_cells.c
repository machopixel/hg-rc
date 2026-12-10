#include "../fx/vec_length.h"
#include "bits_of.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/renderconst.h"
#include "world_cells.h"
static const float g_render27781Point5 = 27781.5f;  /* (was 0x1012b8e8) */

// FUNCTION: HGSIM 0x100881dd
void __cdecl World_CellsNear(float x, float z)
{
    int count = 0;
    int cx, cz, rx, rz, u, v;

    if (g_world.gridOn == 0) {
        g_visibleCells[0] = g_world.currentCell;
        g_visibleCells[1] = 0;
        return;
    }
    cx = Render_Ftol(((double)x + g_gridRings.originX) / g_render55562);
    g_cellWalk.row = (int32_t)Render_Ftol((double)cx + g_renderHalf);
    cz = Render_Ftol(((double)z + g_gridRings.originZ) / g_render55562);
    g_cellWalk.col = (int32_t)Render_Ftol((double)cz + g_renderHalf);
    rx = Render_Ftol(((double)x + g_gridRings.originX) + g_renderHalf) % 0xd90a;
    u = Render_Ftol((double)rx / g_render27781Point5);
    rz = Render_Ftol(((double)z + g_gridRings.originZ) + g_renderHalf) % 0xd90a;
    v = Render_Ftol((double)rz / g_render27781Point5);
    g_cellQuarter = ((uint32_t)u << 1) | (uint32_t)v;
    g_cellWalk.corner = 0;
    while (g_cellWalk.corner < 4) {
        uint32_t k = (uint32_t)g_cellWalk.corner;
        int32_t a = g_cellWalk.row + g_world.ringOffsets[g_cellQuarter][k][0];
        int32_t b = g_cellWalk.col + g_world.ringOffsets[g_cellQuarter][k][1];

        g_cellWalk.corner = (int32_t)(k + 1);
        if (a > -1 && a < 9 && b > -1 && b < 9) {
            void *entry = g_world.cells[a][b].head.entry;

            if (((const CellHead *)entry)->objects != 0) {   /* the cell's object list (+0x08) */
                g_visibleCells[(uint32_t)count] = entry;
                g_visibleCells[(uint32_t)count + 1] = 0;
                count++;
            }
        }
    }
}
