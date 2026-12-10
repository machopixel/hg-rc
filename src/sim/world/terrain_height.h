#ifndef HG_SIM_WORLD_TERRAIN_HEIGHT_H
#define HG_SIM_WORLD_TERRAIN_HEIGHT_H
#include <stdint.h>
#include "../ai/unit_for.h"

/*
 * Picks the grid cell (dword [g_world.currentCell] when [g_world.gridOn] is 0, else World_CellAt(x, z)); with
 * no cell returns the float at 0x101112c4. Otherwise goes through the objects of the cell
 * (chain from cell+0x10, next at +0x10), and for each one of type (+0x34) 5, 8 or 0 calls the
 * function 0x100035df, 0x10001e1f or 0x10002775 respectively as f(object, x, y, z, &result);
 * whenever it returns non-zero and result is above the best so far (start -3.4e38, the float at
 * 0x101112cc) the best is replaced and the three dwords g_collide.normal.. are copied to g_collide.best...
 * Returns the best, or 0.0f when it is not above 0x101112cc. The float comes back in st(0).
 */
float __cdecl Terrain_HeightAt(float x, float y, float z);

#endif
