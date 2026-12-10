/*
 * Functions at 0x1008d36c...
 */
#ifndef HG_SIM_UNSORTED_1008_W5C_H
#define HG_SIM_UNSORTED_1008_W5C_H

#include <stdint.h>
#include "../view/screen_types.h"
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* x87 square root of a double (the C library sqrt). */
#define SIM_SQRT_C hg_sqrt

/*
 * Fills two tables of 0x320 floats: with t = i / 16.0 (the qword at g_mathSixteen), inv = 1.0 / sqrt(t * t + 1.0) (the qword at g_mathOne)
 * is stored at g_fovCos + 4*i and t * inv at g_fovSin + 4*i. The intermediates are doubles (x87 at the 53-bit precision of the loader).
 * Returns 1.
 */
int __cdecl Math_BuildFovTables(void);

#endif
