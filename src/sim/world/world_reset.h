/* Original 0x10087b00 and 0x100883a2. */
#ifndef HG_SIM_UNSORTED_1008_W3R_H
#define HG_SIM_UNSORTED_1008_W3R_H

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Stores the float at 0x1012b8d0 plus x in the float at g_gridRings.originX and plus y in the float at g_gridRings.originZ. */
void __cdecl World_SetGridOrigin(float x, float y);
/*
 * Resets the world grid state: clears g_cellWalk +0xc and g_cellWalk +0x14, calls World_InitRings, clears the 25
 * pointers at g_visibleCells, initialises the 9 x 9 cells of 0x2c bytes (row stride 0x18c) from
 * g_world.cells (word +0 = 0x4000, dwords +4..+0x28 = 0 except +0x24, which points to the cell itself),
 * initialises five more cells in the same way without +0x24 and +0x28 (g_world.single, g_world.outside,
 * g_world.apart, g_world.extra, g_world.last), points g_world.currentCell / c8d0 / c8c8 / c8d4 to four of them and
 * calls World_SetGridOrigin(3979.0f, -3984.5f).
 */
void __cdecl World_ResetCells(void);

#endif
