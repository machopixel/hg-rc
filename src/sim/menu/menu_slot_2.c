#include "../ai/unit_can.h"
#include "../ai/group_profile.h"
#include "../util/access.h"
#include "../data/hud.h"
#include "../data/records10.h"
#include "menu_slot_2.h"

// FUNCTION: HGSIM 0x10010063
int32_t __cdecl Menu_SlotState(int32_t i)
{
    int32_t value = 7;

    if (i < 8)
        value = (int32_t)g_callSlotStates[i];
    return value;
}
