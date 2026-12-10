/*
 * Functions at 0x100d36f5..0x100db0ee. Floating point is x87 in the originals at
 * the 53-bit precision the Windows loader sets: intermediates are doubles, stored results floats.
 */
#ifndef HG_SIM_UNSORTED_100D_W6H_H
#define HG_SIM_UNSORTED_100D_W6H_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Shared by 0x100d8d0a (limit 1e-7f at 0x1012bd68, state 0x5e) and 0x100d9306 (limit 0.0f at 0x1012bd60,
 * state 0xdf): see Fx_MoveOrDropA.
 */
/*
 * With rec = obj[0x57a] and node = obj[0x552]: reads the node's position (Node_GetPosition). While its second float is
 * above the limit: moves the node by ((obj[0x56e] + rec[0x14]) * k, (obj[0x572] - Rand_Mod(10) + rec[0x18]) * k,
 * (obj[0x576] + rec[0x1c]) * k) with k = [0x1015dc80] / 181.0f, Node_Update(node), obj[0x566] = state, returns 1.
 * Otherwise clears bit 0 of the word obj[0x10], Node_UnlinkTree(node), SlotPool_Release(rec[0x20], rec[0]), returns 0.
 */
int __cdecl Fx_MoveOrDropA(FxPtr obj);
int __cdecl Fx_MoveOrDropB(FxPtr obj);
/*
 * Nothing when the distance of (x, y, z) from the camera block at [0x1014cae0] is above its float +0x40, or when
 * SlotPool_Take(owner) or Fx_New(0x10001659, 0x1000320b, slot, 0) gives nothing (the slot is then released).
 * Otherwise fills the new object o from the position and the speed (vx, vy, vz) and lays 0x20 parts (0x2a bytes
 * from o + 0x12) along the speed in steps of a sixteenth, with random offsets from Rand_Mod.
 */
void __cdecl Fx_NewMuzzleFlash(float x, float y, float z, float vx, float vy, float vz, void *owner);

#endif
