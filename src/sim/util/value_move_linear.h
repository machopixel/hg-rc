#ifndef HG_SIM_UTIL_VALUE_MOVE_LINEAR_H
#define HG_SIM_UTIL_VALUE_MOVE_LINEAR_H
#include <stdint.h>

/*
 * p: +0 time of the last call, +4 target, +8 value, +0xc duration. Moves the
 * value toward the target by (target - value) * (time - p[0]) / duration (signed
 * division; the original raises a divide error for a duration of 0), reaching
 * the target when that step is at least the distance. p[0] = dword 0x1015dc78.
 * Returns the new value.
 */
int32_t __cdecl Value_MoveLinear(void *p);

/* value >> 16, arithmetic. */
int __cdecl Word_High(int value);

#endif
