#ifndef HG_SIM_UTIL_SEGMENT_ADVANCE_H
#define HG_SIM_UTIL_SEGMENT_ADVANCE_H
#include <stdint.h>
#include "../ai/segment_advance.h"
#include "../libm/hg_math.h"

struct Segment;
/*
 * Unless the state at +0x34 is already 2: length = sqrt of the squared end - start (computed from the points,
 * not from +0x18), unit direction = (end - start) / length into +0x24..+0x2c, length into +0x30, state = 2.
 */
void __cdecl Segment_ComputeLength(struct Segment *seg);

/*
 * Sets the end point to (x, y, z) and +0x18 = end - start, state = 0; then recomputes like the old state said
 * (1: Segment_Compute, 2: Segment_ComputeLength); any other old state clears the direction and the length (+0x24..+0x30).
 */
void __cdecl Segment_SetEnd(struct Segment *seg, float x, float y, float z);

#endif
