/*
 * Function of HGSIM.DLL at 0x1008a220: links an object into the list of its grid cell (or of the object at
 * [g_world.currentCell]) and into the object list with List_InsertBefore.
 */
#ifndef HG_SIM_UNSORTED_1008_H
#define HG_SIM_UNSORTED_1008_H

#include <stdint.h>
#include "../util/access.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Does nothing unless the object has flag 0x800 (cleared here) and its dword
 * at +0x34 is not 4, and its dword at +4 and [g_world.currentCell] are non-zero.
 * With [g_world.gridOn] set the cell is the one at the 9x9 grid position given by
 * the dwords at +0x8c / +0x90 (g_world.cells + 0x18c * x + 0x2c * y; outside the
 * grid the entry at g_world.outside); otherwise the cell is the object at
 * [g_world.currentCell]. The object becomes the head of the cell's chain (cell +0x10,
 * object +0x10 / +0xc) and is then passed to List_InsertBefore before the cell.
 */
void __cdecl Cell_RelinkFlagged(MdlPtr obj);

#endif
