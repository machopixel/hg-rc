#include "fns_1001.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../misc/fns_1004.h"
#include "../data/readout.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "group_leader_3.h"
#include "unit_find.h"

// FUNCTION: HGSIM 0x100100ca
int32_t __cdecl Unit_SlotOrder(int32_t value)
{
    int32_t result = -1;

    if (value < 8) {
        int index = Unit_FindBySlot(value);

        if (index != -1) {
            uint8_t *block = UADDR(PTRTAB(index), lastTick);   /* the original tests the address +0x19c, never 0 */

            if (block != 0)
                result = (PTRTAB(index))->orderState.s16;
        }
    }
    return result + 1;
}

// FUNCTION: HGSIM 0x100140df
int32_t __cdecl Group_LeaderBit0(UnitPtr obj)
{
    UnitPtr record = PTRTAB(Group_Leader(obj->group.s32));
    GearPtr owner = record->gearRec;

    return (owner->flags & 1) != 0;
}
