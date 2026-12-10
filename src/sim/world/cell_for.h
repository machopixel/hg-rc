/*
 * Functions at 0x10083530..0x10088804.
 */
#ifndef HG_SIM_UNSORTED_1008_W7N_H
#define HG_SIM_UNSORTED_1008_W7N_H
#include "../util/access.h"
#include "../hud/cell_for.h"
#include "../data/world.h"

#include <stdint.h>
#include "../libm/hg_math.h"
#include "../core/game_toggle.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library sqrt (double argument, result in st(0)). */
#define W7N8_CALL_100fca04 hg_sqrt

/*
 * Sets up the 8-bit off-screen bitmap once ([0x1017b3c0] = GetDC of the window [0x1017b8f0]; 0 when it is already
 * set): unless the display driver [0x1015e688] is of kind 2 it is shut down (its +0x10), 0x100381d0(0x1014af28)
 * runs when [0x1015e9bc] differs from [0x1014af2c] and the driver becomes [0x1013a2a0]. Then the DIB header for
 * width x height, the identity colour table 0x109e38e8, the palette (-1 when Gdi_SetPalette fails) and a zeroed
 * pixel block from HeapAlloc: out = {pixels, width - 1, height - 1, 0x109e38c0, 0} (2 when the allocation fails).
 * Returns 1 after Gdi_ReleaseBitmap when Screen_PresentBitmap succeeds, else sets [0x1017b7d8] and returns 0.
 */
struct GfxScreenImage;
int __cdecl Gdi_SetupBitmap(struct GfxScreenImage *out, int width, int height);
/*
 * The 9 x 9 grid cell (0x2c bytes at g_world.cells, 0x18c per column) of the object's position (from its object
 * +0x28, else +0x44 / +0x4c): column trunc(trunc((x + [g_gridRings.originX]) / [0x1012b8e0]) + [0x1012b8e4]), row the same
 * with z and [g_gridRings.originZ]; both are stored at +0x8c / +0x90. Outside the grid the cell is g_world.outside, for
 * objects with flag 0x1000 g_world.apart. An object whose first 4 name bytes (+0xa0) match "TL1M" (Crt_StrNICmp) is
 * entered in the cell (+0x28); with "BO" at +0xa6 it also calls World_SetGridOrigin(-x, -z). Returns the cell.
 */
CellHead *__cdecl Cell_ForObject(MdlPtr obj);

/*
 * Grid cell of a scene object (word +0 flags, +0x28 its node, +0x8c/+0x90 its cell): when the grid is on
 * ([g_world.gridOn]) and the object is not out of the grid (flag 0x1000), takes the node position (Node_GetPosition),
 * column = trunc(trunc((x + [g_gridRings.originX]) / [0x1012b8e0]) + [0x1012b8e4]), row the same with z and [g_gridRings.originZ];
 * when the cell changed: Cell_MoveObject(node, column, row) inside the 9 x 9 grid, else Cell_RelinkTree(node).
 */
void __cdecl Cell_ForSceneObject(struct ModelObject *obj);

#endif
