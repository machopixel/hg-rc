/*
 * Functions of 0x100bf9a1..0x100c6eae.
 */
#ifndef HG_SIM_UNSORTED_100C_W5A_H
#define HG_SIM_UNSORTED_100C_W5A_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * (object, 16-bit value); it only reads the low word of the second argument, the original leaves the upper half of a
 * register there.
 */
/* The C library's fmod(x, y). */
#define W5A_FMOD hg_fmod

/*
 * Calls Unit_SetJumpjetEnabled(obj, 0), then: word +0x1fa = word +0x1f8, word +0x1f8 = 0xffff, dwords +0x200, +0x204,
 * +0x218, +0x21c = 0, word +0x1a8 = word +0x1aa and 0x1001403a(obj, word +0x1aa).
 */
void __cdecl Ai_ClearOrder(UnitPtr obj);
/*
 * Ai_ShotsNear(obj) == 0: dword obj + 0x1fc = 0x16, returns 1. Otherwise 0x100c4d63(obj) != 0: +0x1fc =
 * 0x17, returns -1. Otherwise +0x1fc = -1, returns 0.
 */
int __cdecl Ai_CheckEngage(UnitPtr obj);
/*
 * Sets the dword obj + 0xf0 to key with 0x1001403a, then computes fmod(Unit_HeadingError(obj) + 360.0, 360.0),
 * restores the old dword with 0x1001403a and returns the float (in st(0)).
 */
float __cdecl Unit_BearingTo(UnitPtr obj, int16_t key);
/*
 * -1 for a null obj. Otherwise calls 0x10033eb3(obj[0x58], obj[0x5c], obj[0x60], 28000.0f bits, &out) and
 * returns 1 when it returned a non-zero count and wrote a non-zero out (out starts as 0), else 0.
 */
int __cdecl Unit_HasNearEntries(UnitPtr obj);

#endif
