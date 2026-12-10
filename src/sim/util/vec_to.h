#ifndef HG_SIM_UTIL_VEC_TO_H
#define HG_SIM_UTIL_VEC_TO_H
#include <stdint.h>
#include "../ai/ai_state_2.h"
#include "../files/crt_f.h"
#include "../libm/hg_math.h"

/* ---- util/vec_to.c: target choice and relative positions ---- */
/*
 * For the difference (dx, dy, dz): a = 0x1008486e(dx, dz); c = dx / 0x10084766(a) when |dz| < |dx| (or not
 * comparable), else dz / 0x10084766(a + [0x1012bc58]); d = 0x1008486e(dy, c); b = c / 0x10084766(d +
 * [0x1012bc58]). A divisor whose size is below [0x1012bc54] (or NaN) gives 0 instead. Stores a, c, b, d in that
 * order (0x1008486e / 0x10084766 answer float values in st(0); fabs is OpenLibm's hg_fabs).
 */
void __cdecl Vec_ToAngles(float dx, float dy, float dz, float *a, float *b, float *c, float *d);

#endif
