#include "fns.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../view/view.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "target_flags.h"

// FUNCTION: HGSIM 0x1000c172
void __cdecl Ai_RandomHold(UnitPtr obj)
{
    GearPtr record = obj->gearRec;

    /* The original also loads the 0x28 field of that table entry and never uses it; the read is kept so a bad entry faults as before. */
    (void)*(volatile uint32_t *)(UADDR(PTRTAB(((s32a)g_playerSelf)), gearRec));
    if (Rand_Mod(100) < obj->at1e8.s32)
        record->stateFlags |= 0x80;
    if (obj->kind.s32 == 8 || obj->kind.s32 == 5)
        record->stateFlags |= 0x80;
}

// FUNCTION: HGSIM 0x1000c680
int32_t __cdecl Target_IsVehicle(UnitPtr obj)
{
    uint32_t flags;

    if (obj == 0)
        return -1;
    flags = obj->selection.u32;
    if ((flags & 0x200) != 0 && Unit_IsVehicleKind((PTRTAB(flags & 0xff))->kind.s32) != 0)
        return 1;
    return 0;
}
