#ifndef HG_SIM_WEAPON_SHOT_RELEASE_H
#define HG_SIM_WEAPON_SHOT_RELEASE_H
#include "../util/access.h"
#include <stdint.h>
#include "../routines.h"
#include "../world/obj_bounds.h"

/*
 * Releases the 0x156-byte record index of g_shots: [g_shotWatch.watched] = -1 when its +0x60 is set, Node_UnlinkTree and
 * Node_UnlinkCellsTree on its tree +0x3c, Light_Free(+0x68), Attach_Unlink(+0x6c), both set to -1; when flag is set
 * 0x100246b3(+0x50, a, +8, b, c, d, e, f, g, 0, 0, 0) (+8 read before the releases); then Shot_Reset(index).
 */
void __cdecl Shot_Release(MdlPtr a, int index, int flag, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f,
                          uint32_t g);

/*
 * [0x1015dbd0] = 10000.0, 0x100d3510(0x12, 2 * [g_effectDefs +0x528], 2), copies the point obj + 0x58 to 0x1015dbf8,
 * [0x1015dc0c] = 2 * [g_effectDefs +0x528], [0x1015dbf4] = 0 and returns Fx_SpawnSimple(-2, 0x16, point, point). Before that it
 * looks for an entry of the 0x2c-byte table g_effectSlots (from the last of 256) with +0x24 == 0x16 and an object whose
 * +0x8c is set (only to store 10000.0 again).
 */
uint32_t __cdecl Blast_Radius(UnitPtr obj);

#endif
