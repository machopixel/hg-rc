/*
 * 0x1008b757 and 0x1008b773 (built on Sound_PlayNamed) and 0x10084b57, which calls the C library square root.
 */
#ifndef HG_SIM_UNSORTED_1008_W5X_H
#define HG_SIM_UNSORTED_1008_W5X_H

#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library's sqrt (a double on the stack, the result in st(0)). */
#define SIM_CALL_100fca04 hg_sqrt

/*
 * sqrt(a * a + b * b), computed in doubles. The original returns the double in st(0) without rounding it to a
 * float (it also stores a float copy in a local nobody reads), and its caller compares it against a double
 * constant, so this returns the double.
 */
double __cdecl Math_Hypot(float a, float b);

#endif
