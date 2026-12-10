#ifndef HG_SIM_FX_DEBRIS_LAUNCH_H
#define HG_SIM_FX_DEBRIS_LAUNCH_H
#include <stdint.h>
#include "../world/collide_nearest.h"

/*
 * Record `index` (0x30 bytes at g_debris) with a non-zero dword at +4: floats at +8,+0x10,+0xc
 * and +0x14,+0x18,+0x1c get values from six calls of Rand_NextTable scaled by the floats at
 * 0x10111284, 0x1013abc4, 0x10111288 and 0x1011128c; if the object at +4 has a pointer at +0x8c,
 * +0x24 = its +0x44, +0x28 = its +0x48 + its +0x3c, +0x2c = its +0x4c.
 */
void __cdecl Debris_RandomVelocity(int index);

/*
 * Record `index` as above: calls Debris_RandomVelocity, scales the vector at +8 to at most the length of
 * (x, y, z) times the float at 0x10111290 (lengths by Vec_Length), then adds (x, y, z) to it.
 * Does nothing without the object at +4 or when (x, y, z) has length exactly the float at 0x1011129c.
 */
void __cdecl Debris_Launch(int index, float x, float y, float z);

#endif
