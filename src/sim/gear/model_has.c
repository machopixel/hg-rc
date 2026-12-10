#include "../fx/view_request.h"
#include "../data/readout.h"
#include "../util/access.h"
#include "../data/state9.h"
#include "model_has.h"

// FUNCTION: HGSIM 0x1009a6b3
int __cdecl Model_HasBit(const struct NavPoint *obj, int bit)
{
    /* Bug fix: reached (0x20) and by this side. 1.0 / 1.2 test `(1 << side) == 0 && sides == 0`,
       which never holds, so they answered yes for every side once any side had reached the point. */
    if (((int16_t)obj->flags & 0x20) != 0 && ((uint32_t)obj->sides & (1u << (bit & 31))) != 0)
        return 1;
    return 0;
}
