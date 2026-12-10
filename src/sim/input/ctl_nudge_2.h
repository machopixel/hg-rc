#ifndef HG_SIM_INPUT_CTL_NUDGE_2_H
#define HG_SIM_INPUT_CTL_NUDGE_2_H
#include <stdint.h>
#include "../ai/radio_expire.h"
#include "../libm/hg_math.h"

/* Ctl_NudgeClamped(f / 11520 (the float at 0x1011114c), 2 * n, 1). */
float __cdecl Ctl_NudgeFine(const void *unused, float f, int n);

/*
 * x + n * 2^-16 limited to [-1/64, 1/64] (the floats at 0x1011116c, 0x10111118, 0x10111170). When flag is set, n
 * is first negated when its sign (-1, 0, 1) differs from the sign of x, which counts as 0 when |x| < 1e-7
 * (0x10111120) or x is a NaN.
 */
float __cdecl Ctl_NudgeClamped(float x, int n, int flag);

#endif
