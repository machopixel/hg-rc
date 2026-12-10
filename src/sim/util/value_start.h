#ifndef HG_SIM_UTIL_VALUE_START_H
#define HG_SIM_UTIL_VALUE_START_H
#include <stdint.h>

/* p[1] = a, p[2] = b, p[3] = trunc(d * double 0x101115d8), p[0] = dword 0x1015dc78; returns 1 when p[3] > 0. */
int __cdecl Value_StartTimed(int32_t *p, int a, int b, double d);

#endif
