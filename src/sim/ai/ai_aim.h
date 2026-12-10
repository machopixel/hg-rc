/*
 * Functions around 0x100c0558..0x100ccaa0.
 */
#ifndef HG_SIM_UNSORTED_100C_W5B_H
#define HG_SIM_UNSORTED_100C_W5B_H


#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Takes a double on the stack, returns its absolute value in st(0). */
#define SIM_FABS hg_fabs

/*
 * Unit_SetStraffe(obj, obj[0x218]); 0x1001403a(obj, word obj[0x1aa]); Ai_FireTick(obj, Unit_HeadingError(obj)); and, when the dword
 * obj[0x204] is less than [0x1015dc78] (signed), Unit_SetStraffe(obj, 2).
 */
void __cdecl Ai_StanceStep(UnitPtr obj);
/* 0x1001403a(obj, value); Ai_FireTick(obj, Unit_HeadingError(obj)); returns 0 when float obj[0xe0] + [g_state2000] is greater than float obj[0x5c], else 1. */
/*
 * 1 when the block b = obj[0x28] has dword +0x510 of 6 or more (signed), |float b[0x540]| is at least [g_stateTiny] and
 * (int)float b[0x4e8] (truncated like _ftol) is less than limit (signed); else 0.
 */
int __cdecl Ai_ClimbAllowed(UnitPtr obj, int limit);

#endif
