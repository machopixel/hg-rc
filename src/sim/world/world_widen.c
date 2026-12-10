#include "../misc/fns_100d.h"
#include "../data/records10.h"
#include "world_widen.h"

// FUNCTION: HGSIM 0x100dcbe0
uint32_t __cdecl World_WidenFlags(uint32_t flags)
{
    if (flags & 0x730)
        flags |= 0x730;
    if (flags & 3)
        flags |= 3;
    return flags;
}
