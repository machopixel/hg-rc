#ifndef HG_SIM_UTIL_SEGMENT_SLAB_H
#define HG_SIM_UTIL_SEGMENT_SLAB_H
#include <stdint.h>
#include "../fx/fx_step_2.h"
#include "../libm/hg_math.h"

/*
 * Copies the text `src` to `dst`, letters ([0x1015965c] > 1: Crt_IsCType(c, 0x103), else the class table at
 * [0x10159450]) converted to upper case by 0x100ff280. Returns the address of the copied terminating zero.
 */
char *__cdecl Str_CopyUpper(char *dst, const char *src);

/*
 * Slab test of one axis: p position, d direction, [lo, hi] the slab. When |d| (0x100fcb70) is below the float
 * at 0x1012ba08: returns 1 when p is outside the slab, else stores -/+3.4e38. Otherwise t = (lo - p) / d and
 * (hi - p) / d. Stores the smaller at *outNear and the larger at *outFar (raw float bits) and returns 0.
 */
int __cdecl Segment_SlabClip(float p, float d, float lo, float hi, uint32_t *outNear, uint32_t *outFar);

#endif
