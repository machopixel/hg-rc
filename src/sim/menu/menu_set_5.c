#include "../ai/menu_set.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../ai/hudobj_fill.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../sound/gdi_set.h"
#include "../../platform/music.h"
#include "../ai/unit_pick.h"
#include "../debug/unit_handle.h"
#include "../ai/gear_apply.h"
#include "../data/readout.h"
#include "../data/settings.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../ai/unit_find.h"
#include "../ai/unit_handle.h"
#include "menu_set_5.h"

/* The three state changes below are the same except for the stored value and the code. */
static void SetState(int index, uint32_t state, uint32_t code)
{
    int slot;
    GearPtr sub;

    if (index >= 8)
        return;
    slot = Unit_FindBySlot(index);
    if (slot == -1)
        return;
    sub = UNIT(slot)->gearRec;
    if (sub->mode.s32 != 2)
        return;
    g_callSlotStates[index] = state;
    Unit_HandleSelection(index, (int16_t)(code));
}

// FUNCTION: HGSIM 0x1001042f
void __cdecl Menu_SetState2D(int index, int unused)
{
    SetState(index, 2, 0xd);
}

// FUNCTION: HGSIM 0x10010564
void __cdecl Menu_SetState22(int index, int unused)
{
    SetState(index, 2, 2);
}

// FUNCTION: HGSIM 0x10010699
void __cdecl Menu_SetState47(int index, int unused)
{
    SetState(index, 4, 7);
}
