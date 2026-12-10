/*
 * Functions in 0x10020256..0x100273a1 (sound requests by kind, the per-tick updates of the effect tables g_shots /
 * g_beams / g_effectSlots, the aiming of the mounted objects, damage of the 0x50-byte records at 0x109e9ba0 and the
 * loading of a named resource set). Floating point as in sound/mono_show.h.
 */
#ifndef HG_SIM_UNSORTED_1002_W8T_H
#define HG_SIM_UNSORTED_1002_W8T_H

#include <stdint.h>
#include "../data/shots.h"
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* per-entry updates of the table g_shots (kinds 0 and 3) and g_beams (by index). */
/* The C library fmod (x, y) of the DLL on doubles; the result in st(0) (0x100fcb30). */
#define W8T_FMOD_1002 hg_fmod
/* A C library function of the DLL on a double, the result in st(0) (0x100fcc74). */
#define W8T_CALL_100fcc74 hg_asin

/* Advances the timers +0x30 (up) and +0x34 (down) by the frame ticks [0x1015dc80] of the active entries of the
 * 0x156-byte tables g_shots (0x200, calling 0x100232d7 / 0x100225c7 by kind) and, unless [0x1017b92c],
 * g_beams (0x14, calling 0x10021e8c). Clears the dword [0x1017694c] points to. */
void __cdecl Shot_TickAll(void);

/* Aims obj at its target (+0x40, kind +0x44: 0x200 object of the pointer table, 0x400 record of 0x109e9ba0)
 * from the point (x, y, z): see the code. */
void __cdecl Shot_AimAtTarget(ShotRecord *obj, float x, float y, float z, float *p, float *q, float *r);

#endif
