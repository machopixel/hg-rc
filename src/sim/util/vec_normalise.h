/*
 * Functions of 0x10060882..0x1006ab98. The floating point follows the conventions of world/bits_of.h: every
 * intermediate is a double, and a float is stored where the original stored one.
 */
#ifndef HG_SIM_UNSORTED_1006_W5A_H
#define HG_SIM_UNSORTED_1006_W5A_H

#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library's square root (a double on the stack, the result in st(0)). */
#define W5A_SQRT hg_sqrt
/* The C library's absolute value of a double. */
#define W5A_FABS hg_fabs
/* The C library's floating point remainder fmod(x, y). */
#define W5A_FMOD hg_fmod

/*
 * With s = sine-table(ang / 2.0) and k = sine-table(ang / 2.0 + 90.0): out[0..2] = s * (a, b, c) and
 * out[3] = k. Asserts (expression "out", file MATRIX.C, line 0x2a2) first when out is null.
 */
void __cdecl Quat_FromAxisAngle(float a, float b, float c, float ang, float *out);
/*
 * Does nothing when any output pointer is null or fabs(ang) is below the float at g_rangeTiny (or NaN).
 * Otherwise with s = sine-table(ang + 90.0) and k = sine-table(ang): *p1 = a * s + c * k, *p2 = the dword
 * bits, *p3 = c * s - a * k.
 */
void __cdecl Vec_RotateXZ(float a, uint32_t bits, float c, float ang, float *p1, uint32_t *p2, float *p3);

#endif
