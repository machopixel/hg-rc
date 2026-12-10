#ifndef HG_SIM_WORLD_CELL_MOVE_H
#define HG_SIM_WORLD_CELL_MOVE_H
#include <stdint.h>
#include "../hud/camera_pop.h"
#include "../libm/hg_math.h"

/*
 * For every node of the tree `node` (first child at +4, next sibling at +8) that has an object at +0x8c:
 * takes the object out of its cell and links it into the list of the cell at g_world.outside, and sets its cell
 * row/column (+0x8c/+0x90) to 9999. Does nothing while [g_world.gridOn] is 0.
 */
void __cdecl Cell_RelinkTree(NodePtr node);

/*
 * Moves the object of `node` (+0x8c) into the cell (row, col) of the grid at g_world.cells (0x18c bytes per
 * row, 0x2c per cell) and stores row/col in the object (+0x8c/+0x90), then does the same for the children
 * whose object is not flagged 0x1000 with kind (word +2 & 0xf0) 0x70. Does nothing while [g_world.gridOn] is 0.
 */
void __cdecl Cell_MoveObject(NodePtr node, int32_t row, int32_t col);

/*
 * Frees the objects of the cell lists: with [g_world.gridOn] set, every cell of the 9 x 9 grid and the list at
 * g_world.outside; otherwise the list at g_world.single when that cell is the current one ([g_world.currentCell]); then, when it
 * is, the lists at g_world.apart, g_world.last and g_world.extra. Each list is emptied from its head (+8) with
 * Cell_Remove and Obj_FreeBlocks until a head stays in place.
 */
void __cdecl World_FreeCells(void);

#endif
