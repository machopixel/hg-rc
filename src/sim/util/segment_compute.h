#ifndef HG_SIM_UTIL_SEGMENT_COMPUTE_H
#define HG_SIM_UTIL_SEGMENT_COMPUTE_H
#include <stdint.h>
#include "../ai/segment_compute.h"

struct Segment;
/* The segment's length (computed first when +0x34 is 0), returned in st(0) like the original. */
float __cdecl Segment_Length(struct Segment *seg);

/* Computes length, unit direction and the valid flag when the flag is 0 and the length is greater than the float at 0x1012ba04. */
void __cdecl Segment_Compute(struct Segment *seg);

/* Sets the end point to start + t * unit direction, recomputes the delta, stores t as the length. Does nothing if the segment has no length. */
void __cdecl Segment_PointAt(struct Segment *seg, float t);

#endif
