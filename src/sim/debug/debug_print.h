/*
 * Functions of 0x1008349a..0x1008fce3.
 */
#ifndef HG_SIM_UNSORTED_1008_W5A_H
#define HG_SIM_UNSORTED_1008_W5A_H

#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Sine and arc tangent from OpenLibm (hg_sin, hg_atan), in place of the C library's 0x100ff644 / 0x10100044. */
#define W5A_SIN hg_sin
#define W5A_ATAN hg_atan

/*
 * Fills the float tables of 0x201 entries at 0x103719a0 (entry i = sin(i * 0.003067961572265625), the last one
 * 1.0) and at g_atanTable (entry i = atan(i / 512.0) * 57.29577957855229, the last one 45.0). Returns 1.
 */
int __cdecl Trig_InitTables(void);

#endif
