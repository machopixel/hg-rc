/*
 * Functions at 0x1009xxxx: effect objects of the pool of Fx_New (0x57e bytes each), their per-tick updates, and a few
 * state switches.
 *
 * Effect object fields as these functions use them: +0xc state, word +0x10 flags (bit 0 = alive),
 * +0x12 16 particles of 0x2a bytes (floats +0, +4, +8 position, +0xc, +0x10, +0x14 speed, word +0x18 = 1,
 * dword +0x1a), +0x552 the scene node (its +0x8c block gets the position and size), +0x55e start tick
 * (from [0x1015dc78]), +0x562 lifetime in ticks, +0x566 and +0x56a values the update picks from byte tables,
 * floats +0x56e, +0x572, +0x576 the speed, +0x57a the argument of the constructor.
 */
#ifndef HG_SIM_UNSORTED_1009_W6F_H
#define HG_SIM_UNSORTED_1009_W6F_H

#include "../util/access.h"
#include "../data/shots.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Limit +0x562: copies 6 dwords from the record +0x57a to +0x12.., the node position from +0x12/+0x16/+0x1a. */
int32_t __cdecl Fx_StepFollow(FxPtr obj);
/* As Fx_StepFollow with the position from +0x1e/+0x22/+0x26, and Sound_StopByName("AFXWLLLC") at the end. */
int32_t __cdecl Fx_StepFollowWall(FxPtr obj);
/*
 * Limit 90: moves the node by (+0x56e, +0x572 + random 0..9, +0x576), +0x566 = byte table 0x1036f050
 * [trunc(age / 90 * 3)], +0x56a = 1.
 */
int32_t __cdecl Fx_StepRise(FxPtr obj);
/* As Fx_StepRise with the byte table 0x10215b18. */
int32_t __cdecl Fx_StepRise2(FxPtr obj);
/* As Fx_StepRise with +0x566 from the byte table 0x10215bc0 and +0x56a from 0x10215bb0 (same index). */
int32_t __cdecl Fx_StepRise3(FxPtr obj);
/* Limit 22: as Fx_StepRise, +0x566 = byte table 0x101d09c0[trunc(age / 22 * 15)], +0x56a unchanged. */
int32_t __cdecl Fx_StepRise22(FxPtr obj);
/* Limit 45: moves the node by (+0x56e, +0x572, +0x576), +0x566 = 0x1f. */
int32_t __cdecl Fx_StepMove45(FxPtr obj);

/*
 * Effect constructor: unless the effect count [g_fxCount] + 1 reaches [g_fxPool.capacity], takes an object of the
 * pool with two code addresses of the DLL and `arg`, lifetime rec[+0x34] - rec[+0x30], +0x566 = param, resets
 * the node block, counts the effect, starts the sound "AFXWLLLC" and sets the state 0xd.
 */
void __cdecl Fx_NewEffect(void *arg, const ShotRecord *rec, uint32_t param);

/*
 * Particle effect constructors at (x, y, z) with speed (sx, sy, sz): nothing happens when the point is
 * farther from the camera ([0x1014cae0] +0/+4/+8) than its range (+0x40, distance by Vec_Length) or when
 * the pool or the effect count is exhausted. The node block gets the position and the size |speed|.
 */
/* type 0, 1, 2 picks the code addresses; 16 particles scattered by random 0..9 - 5 and speed random 0..39 - 20 around (speed / -5, -10, speed / -5). */
void __cdecl Fx_NewBurst(float x, float y, float z, float sx, float sy, float sz, int32_t type);
/* Particles along speed / 16 steps, each with one of two 64-byte records at 0x10215b20 (random). */
void __cdecl Fx_NewTrailA(float x, float y, float z, float sx, float sy, float sz);
/* Particles along speed / 16 steps. */
void __cdecl Fx_NewTrail(float x, float y, float z, float sx, float sy, float sz);
/* Particles along speed / 16 steps, each scattered by random 0..49 - 25. */
void __cdecl Fx_NewTrailScatter(float x, float y, float z, float sx, float sy, float sz);
/* Speed / 8; particles along speed / 16 steps scattered by 0..9 - 5, 0..49 - 25, 0..9 - 5. */
void __cdecl Fx_NewDustFast(float x, float y, float z, float sx, float sy, float sz);

#endif
