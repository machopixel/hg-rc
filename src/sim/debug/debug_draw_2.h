#ifndef HG_SIM_DEBUG_DEBUG_DRAW_2_H
#define HG_SIM_DEBUG_DEBUG_DRAW_2_H
#include <stdint.h>
#include "../gear/obj_tree.h"
#include "../libm/hg_math.h"

/*
 * When [g_world.gridOn] and [g_world.drawMarkers] are set: draws Render_DrawGroundSquare markers over the 9 x 9 grid around the camera
 * ([0x1014cae0]), at the ground height (Cell_TestPoint) or at the position of the cell record at g_world.cells[][].volume, then
 * for the cell under the camera and at the camera itself.
 */
void __cdecl Debug_DrawGrid(void);

#endif
