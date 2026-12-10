#ifndef HG_SIM_UTIL_MATH_SLOPE_H
#define HG_SIM_UTIL_MATH_SLOPE_H
#include <stdint.h>
#include "../core/game_pause.h"

/*
 * s = sqrt(a) (Sim_100fcb70 on the double of a). When s is below 1.0e-7 (or not a number) returns 1; otherwise stores
 * b / a (computed in double, stored as float) at *out and returns 0.
 */
int __cdecl Math_SlopeOrOne(float a, float b, float *out);

#endif
