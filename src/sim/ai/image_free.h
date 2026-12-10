/*
 * Functions at 0x1001555c..0x1001ffc8.
 */
#ifndef HG_SIM_UNSORTED_1001_W5C_H
#define HG_SIM_UNSORTED_1001_W5C_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* x87 fmod(x, y) of the C library (the name "fmod" is in its error structure at 0x101593f0). */
#define SIM_FMOD hg_fmod

/* With nothing stored (count at +0x198 is 0) calls 0x10015630 with the two words, otherwise stores them as the dword at obj+0x180+4*count. */
void __cdecl Unit_QueueAction(UnitPtr obj, int16_t a, int16_t b);
/* Sets obj+0xf0 to the sign-extended word, calls 0x100cbdb8, and sets the word at +0x1a8 from +0x118 (when bit 8 of the argument is set) or +0xf0. */
void __cdecl Unit_SetTargetStep(UnitPtr obj, int16_t value);
/*
 * The floating-point part of the original keeps its intermediates in x87 registers at the 53-bit precision the Windows loader
 * sets, so every intermediate is a double here and only the stored results are floats.
 *
 * r = fmod(Unit_HeadingError(obj), 360.0); stores a float in the record at obj+0x54, at +0xc: 819.2 when r > 45.0, -819.2 when r < -45.0
 * (or r is NaN), else r / 45.0 * 819.2 (the constants are the floats at 0x10111140, 0x10111154 and 0x10111158). Returns the value
 * of Unit_HeadingError (a float, in st(0) as in the original).
 */
float __cdecl Ai_HeadingSpeed(UnitPtr obj);

#endif
