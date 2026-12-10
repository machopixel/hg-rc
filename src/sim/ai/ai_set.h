/*
 * Function at 0x100c00c7.
 */
#ifndef HG_SIM_UNSORTED_100C_W5C_H
#define HG_SIM_UNSORTED_100C_W5C_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Takes a double on the stack, returns its absolute value in st(0). */
#define SIM_FABS_C hg_fabs

/* Looks up the entry for obj+4 with Nav_Add; if there is one (not -1) marks it in the table at 0x109a8648 (0x54-byte entries) and calls Unit_SetTargetStep(obj, 0x100). */
void __cdecl Nav_Reach(UnitPtr obj, uint32_t a, int16_t b, uint32_t c);

/*
 * Floating point (x87 at the 53-bit precision the Windows loader sets: intermediates are doubles, stored results floats).
 * Returns 1 when fabs(f) > 5.0f (g_state5), and then replaces a float 0 (or NaN) at [obj+0x54]+8 with 0.001f; else 0.
 */
int __cdecl Ai_SetTurnSpeed(UnitPtr obj, float f);

#endif
