#ifndef HG_SIM_WORLD_CELL_FILE_H
#define HG_SIM_WORLD_CELL_FILE_H
#include "../util/access.h"
#include <stdint.h>
#include "../hud/pane_draw.h"
#include "../libm/hg_math.h"

/*
 * Files a scene object (flags word +0) in a cell list: +0x8c / +0x90 = 9999, linked (Cell_InsertAfter) behind the
 * list Cell_ForObject gives (when [g_world.gridOn] is set) or behind g_world.apart (flag 0x1000) / g_world.single; kind
 * +0x34 = 4 sets flag 0x800. Without flag 0x800: when [g_world.gridOn] is set the position (node +0x28 through
 * Node_GetPosition, else +0x44 / +0x4c) picks the cell trunc(trunc((p + offset) / size) + 0.5) of the 9 x 9 grid at
 * g_world.cells (0x18c per column, 0x2c per row; outside it the cell [g_world.outsideCell]); else the cell is g_world.single.
 * The object goes to the front of the cell's list +0x10 (prev +0xc, next +0x10) and List_InsertBefore(obj, cell).
 * Does nothing unless [g_world.currentCell] is g_world.single.
 */
void __cdecl Cell_FileObject(MdlPtr obj);

#endif
