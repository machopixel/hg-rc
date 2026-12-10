#include "../world/model_level.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/texts.h"
#include "target_is.h"

// FUNCTION: HGSIM 0x1000c627
int __cdecl Target_IsKind9(UnitPtr obj)
{
    uint32_t flags;

    if (obj == NULL)
        return -1;
    flags = obj->selection.u32;
    if ((flags & 0x200) != 0 && (PTRTAB(flags & 0xff))->kind.u32 == 9)
        return 1;
    return 0;
}
