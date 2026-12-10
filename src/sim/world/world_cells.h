#ifndef HG_SIM_WORLD_WORLD_CELLS_H
#define HG_SIM_WORLD_WORLD_CELLS_H
#include <stdint.h>
#include "../fx/vec_length.h"

/*
 * Fills the list of pointers at g_visibleCells (terminated by a zero) with the
 * cell records of the 9 x 9 grid at g_world.cells[][].head.entry (0x18c bytes per column, 0x2c
 * per row) that lie in the up to four cells next to (x, z) and have a non-zero
 * dword at +8. Without the grid flag [g_world.gridOn] the list is the single entry
 * [g_world.currentCell]. Leaves its working values in g_cellQuarter, g_cellWalk +0xc, g_cellWalk +0x14
 * and g_cellWalk +0x18.
 */
void __cdecl World_CellsNear(float x, float z);

#endif
