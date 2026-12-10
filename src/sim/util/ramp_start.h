#ifndef HG_SIM_UTIL_RAMP_START_H
#define HG_SIM_UTIL_RAMP_START_H
#include <stdint.h>
#include "../view/camera_ground.h"

/*
 * Fills the record: +4 = a, +8 = b, +0xc = (float)(d * 181.0 [0x101115d8]), +0 = dword [0x1015dc78].
 * Returns 1 when the float at +0xc is above the float at 0x101115e0, else 0.
 */
int __cdecl Ramp_Start(void *rec, uint32_t a, uint32_t b, double d);

/* Like Ramp_Start, plus +0x10 = e, and the limit is the float at 0x101115e4. */
int __cdecl Value_MoveLinearLimited(void *rec, uint32_t a, uint32_t b, double d, uint32_t e);

#endif
