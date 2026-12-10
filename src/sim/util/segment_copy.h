#ifndef HG_SIM_UTIL_SEGMENT_COPY_H
#define HG_SIM_UTIL_SEGMENT_COPY_H
#include <stdint.h>
#include "../world/gear_copy.h"

/* Mem_Move(dst, src, 0x38); returns dst. */
struct Segment;
struct Segment *__cdecl Segment_Copy(struct Segment *dst, const struct Segment *src);

#endif
