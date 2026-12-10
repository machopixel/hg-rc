#include "target_mark.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/game9.h"

// FUNCTION: HGSIM 0x100ca96a
void __cdecl Target_MarkCurrent(void)
{
    UnitPtr obj = PTRTAB(g_playerSelf);

    obj->selection.u32 = obj->selection.u32 | 0x1000;
}
