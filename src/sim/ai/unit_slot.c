#include "../debug/model_add.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../debug/debug_fix.h"
#include "../data/sim9.h"
#include "group_leader_2.h"
#include "unit_find.h"
#include "../menu/menu_fill.h"
#include "unit_slot.h"

// FUNCTION: HGSIM 0x1000fe60
int __cdecl Unit_SlotUsable(int slot)
{
    int32_t n = (int32_t)(Group_LeaderCount() - 1);
    int result = !(slot > n && slot != 4);

    if (result) {
        uint32_t index = (uint32_t)Unit_FindBySlot(slot);

        result = index < ((u32a)g_unitCount) && UNIT(index)->orderState.s16 != 0xc;
    }
    return result;
}
