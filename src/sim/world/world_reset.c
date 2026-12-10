#include "world_reset.h"
#include "world_grid.h"
#include "../render/render_defs_3.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/renderconst.h"
static const float g_render250029 = 250029.0f;  /* (was 0x1012b8d0) */

// FUNCTION: HGSIM 0x10087b00
void __cdecl World_SetGridOrigin(float x, float y)
{
    g_gridRings.originX = (float)((double)g_render250029 + (double)x);
    g_gridRings.originZ = (float)((double)g_render250029 + (double)y);
}

/* Fields +4..+0x20 of a cell, then its flags (the word at +2 kept). */
static void ClearCell(CellHead *cell)
{
    cell->link4 = 0;
    cell->objects = 0;
    cell->linkC = 0;
    cell->chain = 0;
    cell->link14 = 0;
    cell->list18 = 0;
    cell->link1c = 0;
    cell->link20 = 0;
    cell->flags = 0x4000;
}

// FUNCTION: HGSIM 0x100883a2
void __cdecl World_ResetCells(void)
{
    int i, j;

    g_cellWalk.col = 0;
    g_cellWalk.row = 0;
    World_InitRings();
    for (i = 0; i < 0x19; i++)
        g_visibleCells[(uint32_t)i] = 0;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            GridCell *cell = &g_world.cells[i][j];

            ClearCell(&cell->head);
            cell->volume = 0;
            cell->head.entry = &cell->head;
        }
    }
    ClearCell(&g_world.outside);
    ClearCell(&g_world.single);
    ClearCell(&g_world.apart);
    ClearCell(&g_world.last);
    ClearCell(&g_world.extra);
    g_world.currentCell = &g_world.single;
    g_world.apartCell = &g_world.apart;
    g_world.outsideCell = &g_world.outside;
    g_world.extraCell = &g_world.extra;
    World_SetGridOrigin(3979.0f, -3984.5f);
}
