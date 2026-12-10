/*
 * Original 0x10088775..0x1008c5e0: the 9x9 grid of cells at g_world.cells (row stride 0x18c, cell 0x2c; the cell's
 * dword +0x24 is what World_CellAt returns) and a palette rotation.
 */
#ifndef HG_SIM_UNSORTED_1008_W3S_H
#define HG_SIM_UNSORTED_1008_W3S_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Grid column = trunc(trunc((x + [g_gridRings.originX]) / [0x1012b8e0]) + [0x1012b8e4]) and row from z the
 * same way with [g_gridRings.originZ]. For a column and row in 0..8 returns the dword +0x24 of the cell
 * (g_world.cells[][].head.entry + column * 0x18c + row * 0x2c), else the dword [g_world.outsideCell].
 */
void *__cdecl World_CellAt(float x, float z);
/*
 * When the word obj+0 has bit 0x1000 and the high nibble of the word at obj+2 is not 7, and obj+4 is
 * non-zero: clears the bit, Cell_UnlinkNode(obj), and relinks obj after the grid cell its
 * position (Node_GetPosition on obj+0x28: x = +0x70, z = +0x78) falls in with Cell_InsertAfter (columns and rows in
 * obj+0x8c / +0x90); outside the grid they become 9999 and the anchor is g_world.outside; with [g_world.gridOn] zero the
 * anchor is g_world.single. Does nothing for NULL.
 */
void __cdecl Cell_RelinkMoved(MdlPtr obj);

#endif
