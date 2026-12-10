#ifndef HG_SIM_UTIL_SEGMENT_STEP_H
#define HG_SIM_UTIL_SEGMENT_STEP_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../weapon/cd_drive.h"

struct Segment;
/*
 * Floating point (x87 at the 53-bit precision the Windows loader sets: intermediates are doubles, stored results floats):
 * unless fabs(obj[+0x1c]) < 1e-7f (0x1012ba08) calls Segment_PointAt(obj, (t - obj[+4]) * obj[+0x30] / obj[+0x1c]).
 */
void __cdecl Segment_StepTo(struct Segment *obj, float t);

#endif
