#include "../world/gear_copy.h"
#include "../data/segment.h"
#include "../world/str_compare.h"
#include "access.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "segment_copy.h"

// FUNCTION: HGSIM 0x1009cfbd
Segment *__cdecl Segment_Copy(Segment *dst, const Segment *src)
{
    return Mem_Move(dst, src, sizeof(Segment));
}
