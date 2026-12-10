/*
 * Functions at 0x1009xxxx: more updates of the effect objects of the pool of Fx_New (layout:+0x10 flags, 16
 * particles of 0x2a bytes from +0x12, +0x552 scene node, +0x55e start tick, +0x562 lifetime, +0x566/+0x56a values
 * from byte tables, +0x56e/+0x572/+0x576 drift, +0x57a source), the spawner of one kind of them, two view-mode
 * switches, the CD status poll, a slab test, an upper-case copy and the drive-letter query.
 *
 * Floating point: computed in double and stored to float where the original stores a float (the x87 runs with a
 * 53-bit mantissa, see world/bits_of.h); truncations go through Render_Ftol. The results are bit-exact.
 */
#ifndef HG_SIM_UNSORTED_1009_W7O_H
#define HG_SIM_UNSORTED_1009_W7O_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* C library function of a double, result in st(0). */
#define W7O_CALL_100fcb70 hg_fabs

/*
 * Effect updates. While the age ([0x1015dc78] - +0x55e) is not above the limit they move the node and return 1;
 * after that they clear bit 0 of +0x10, call Node_UnlinkTree(node) and return 0.
 */
/* Limit +0x562: copies the position (+0xc..+0x14) of the object +0x57a to +0x12/+0x16/+0x1a and moves the node to
   (+0x12, +0x22, +0x26). When expired it first calls 0x100246b3(-2, 0, 0x49, +0x12, +0x16, +0x1a, 0 x6). */
int32_t __cdecl Fx_StepTrailEnd(FxPtr obj);
/* Limit +0x562: drift, +0x56a = byte [0x10215bb0 + trunc(age / limit * [0x1012b954])], +0x566 = 0xfe, every
   particle position += its speed. */
int32_t __cdecl Fx_StepDrift(FxPtr obj);
/* Limit 0xb5: drift, i = trunc(age / [0x1012b960] * [0x1012b954]), +0x56a = byte [0x10217b20 + i], particle
   +0x1e = dword i of the table at particle +0x1a, position += random (-50..49, -10..9, -50..49). */
int32_t __cdecl Fx_StepDriftColour(FxPtr obj);
/* Limit 0x21f: drift, i = trunc(age / [0x1012b96c] * [0x1012b954]), +0x566 = byte [0x10215bd0 + i],
   +0x56a = byte [0x10217b20 + i], every particle position += random -10..9 per axis. */
int32_t __cdecl Fx_StepDriftLong(FxPtr obj);
/* Limit 0x16a: drift, +0x566 = byte [0x10215af0 + trunc(age / [0x1012b974] * [0x1012b954])], every particle
   position += random -30..29 per axis. */
int32_t __cdecl Fx_StepDriftJitter(FxPtr obj);
/* Limit 0xb5: drift, +0x566 = byte [0x10217b90 + trunc(age / [0x1012b960] * [0x1012b954])], +0x56a = 1, every
   particle position = position + node position (Node_GetPosition) + random (-3n..3n-1, n = +0x566). */
int32_t __cdecl Fx_StepDriftAttached(FxPtr obj);

#endif
