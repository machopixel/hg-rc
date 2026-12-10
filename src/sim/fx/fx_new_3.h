#ifndef HG_SIM_FX_FX_NEW_3_H
#define HG_SIM_FX_FX_NEW_3_H
#include <stdint.h>
#include "../routines.h"
#include "../weapon/weapon_fire.h"

/* Unless the point x, y, z is farther from the camera ([0x1014cae0]) than its distance +0x40 (Vec_Length):
 * takes a slot of owner (SlotPool_Take) and makes an object for it with Fx_New(0x100034e0, 0x100034b8, slot,
 * 0) (released again when that fails); slot+4 = object+8, slot+0x14 / +0x1c random in -250..249 (Rand_Mod)
 * and +0x18 = 0; the object moves with v (record +0x50 = length of v, +0x44 = x, y, z; +0x56e = v), its node
 * is set up (Node_RelinkMovedTree, Node_SetLocalPosition(node, x, y, z), Node_Update), +0x55e = [0x1015dc78] and the 32 0x2a-byte
 * points from +0x12 get word +0x18 = 1 and the positions k * v / 16 plus a random offset (0..9 - 5, 0..49 - 25,
 * 0..9 - 5). */
void __cdecl Fx_NewTracer(uint32_t x, uint32_t y, uint32_t z, float vx, float vy, float vz, void *owner);

#endif
