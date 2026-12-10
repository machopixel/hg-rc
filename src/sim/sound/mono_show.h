/*
 * Functions in 0x10007890..0x1000ee23. The mono-screen debug displays (frame rate, position, memory, version line and
 * their dispatcher), the line-of-sight checks around 0x1000a6f0 and the sound-slot functions that use the table
 * [0x1015d0a4]. Floating point follows the original x87 code with the game's control word (53-bit precision): every
 * intermediate is a double and only a store to a float rounds to float (see world/bits_of.h for the FCOM idioms). A
 * truncation to int is the runtime's _ftol (0x100fcb08), written as Render_Ftol (hud/render_submit.h).
 */
#ifndef HG_SIM_UNSORTED_1000_W8T_H
#define HG_SIM_UNSORTED_1000_W8T_H

#include <stdint.h>
#include "../util/access.h"
#include "../data/animtask.h"
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library fmod (x, y) of the DLL on doubles; the result comes back in st(0) (0x100fcb30). */
#define W8T_FMOD_1000 hg_fmod

/*
 * Starts a sound in the slot table [0x1015d0a4] (needs [0x109e369c] and a non-zero first dword, else -2):
 * v = trunc(a4 - (a5 - 0xffff) * ((a4 - 10000) / f[g_sight65535])), below -6000 gives 0, above 0 becomes 0; a9 keeps
 * bits 8..15 and gets 0x32 or the word of table 0x109f1520 for a2 (a2 < 1 with a3 == 0 gives -6); 0x1000e0d9(a2,
 * a3, a9, -1, a8, a10, a11) picks the slot (a negative value is returned as is). In the table the slot gets: +0x1d4
 * the tick count [0x1015dc78] (plus a0 when a0 > [0x1015dc80]), +0x334 a8 (or -1), +0x254 a6, +0x214 a1, +0x294
 * v, +0x54 = 1. Returns the slot.
 */
int32_t __cdecl Sound_StartSlot(int32_t a0, uint32_t a1, int32_t a2, const uint8_t *a3, int32_t a4, int32_t a5, uint32_t a6,
                             int32_t a7, int32_t a8, uint32_t a9, uint32_t a10, UnitPtr a11);

/*
 * Plays the named sound at the point (x, y, z) when it is close enough (0x100cbc6b, the limit [0x1015ebb4], the
 * volume 0x1000f096 and Sound_PlayAt3D). Returns the truncated distance.
 */
int32_t __cdecl Sound_PlayAtPoint(float x, float y, float z, const char *name, int quieter, uint32_t a5, UnitPtr a6);

/*
 * Updates the positional sound obj: stops it (Sound_StopPositional) when out of range, takes a free slot 0xb..0xf of the
 * table [0x1015d0a4] and a handle (0x100282d4) when it has none, and marks the slot active.
 */
void __cdecl Sound_UpdatePositional(SoundTask *obj);

#endif
