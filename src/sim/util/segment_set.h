#ifndef HG_SIM_UTIL_SEGMENT_SET_H
#define HG_SIM_UTIL_SEGMENT_SET_H
#include <stdint.h>
#include "../misc/light_depth.h"

struct Segment;
/*
 * Fills a record: floats +0, +4, +8 = a1, a2, a3; +0x24, +0x28, +0x2c = a4, a5, a6; +0x18, +0x1c, +0x20 =
 * scale * a4, a5, a6; +0xc, +0x10, +0x14 = a1, a2, a3 plus those products; +0x30 = scale; dword +0x34 = 1.
 */
void __cdecl Segment_Set(struct Segment *obj, float a1, float a2, float a3, float a4, float a5, float a6, float scale);

#endif
