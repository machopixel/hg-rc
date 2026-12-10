#include "fns_100c.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../misc/fns.h"
#include "entry_claim.h"
#include "unit_set_6.h"

// FUNCTION: HGSIM 0x100c459f
int __cdecl Entry_MatchesUnit(const unsigned char *entry, UnitPtr other)
{
    int result = 1;

    if (Entry_InUse(entry) != 0) {
        if ((uint32_t)Entry_UnitId(entry) != other->number.u32)
            result = 0;
    }
    return result;
}

// FUNCTION: HGSIM 0x100c48fa
void __cdecl Unit_SetStraffe(UnitPtr obj, int mode)
{
    if (obj == 0 || obj->control == 0)
        return;
    Unit_StopAndStand(obj);
    if (mode == 0) {
        obj->control->straffeRight = 0;
        obj->control->straffeLeft = 1;
    } else if (mode == 1) {
        obj->control->straffeLeft = 0;
        obj->control->straffeRight = 1;
    } else {
        obj->control->straffeLeft = 0;
        obj->control->straffeRight = 0;
    }
}
