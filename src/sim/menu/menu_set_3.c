#include "../sound/menu_set.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../ai/unit_can.h"
#include "../misc/fns_1004.h"
#include "../misc/group_for.h"
#include "../debug/model_add.h"
#include "../net/net_send.h"
#include "../view/view.h"
#include "../world/bits_of.h"
#include "../debug/unit_handle.h"
#include "../ai/audio_get.h"
#include "../ai/group_give.h"
#include "../world/collide_segment.h"
#include "../weapon/shot_add.h"
#include "../data/mono.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "../ai/unit_find.h"
#include "../ai/unit_handle.h"
#include "menu_fill.h"
#include "menu_set_3.h"
#include "../sound/radio_pick.h"
#include "../ai/unit_slot.h"

/* The common body of the three first functions. */
static void SetMode(int value, uint32_t number, int argument)
{
    int index;
    GearPtr block;

    if (value >= 8)
        return;
    index = Unit_FindBySlot(value);
    if (index == -1)
        return;
    block = UNIT(index)->gearRec;
    if (block->mode.s32 != 2)
        return;
    g_callSlotStates[value] = number;
    Unit_HandleSelection(value, (int16_t)(argument));
}

// FUNCTION: HGSIM 0x100104fd
void __cdecl Menu_SetMode2(int value, int unused)
{
    (void)unused;
    SetMode(value, 2, 0xf);
}

// FUNCTION: HGSIM 0x10010632
void __cdecl Menu_SetMode3(int value, int unused)
{
    (void)unused;
    SetMode(value, 3, 5);
}

// FUNCTION: HGSIM 0x10010767
void __cdecl Menu_SetMode6(int value, int unused)
{
    (void)unused;
    SetMode(value, 6, 0xb);
}

// FUNCTION: HGSIM 0x10010951
void __cdecl Menu_SetSlotMode(int mode)
{
    int first = Unit_SlotUsable(1);
    int second = Unit_SlotUsable(2);

    if (mode == 0) {
        if (first != 0 && second == 0)
            mode = 1;
        else if (first == 0 && second != 0)
            mode = 2;
        else if (first == 0 && second == 0)
            return;
    } else {
        if (mode == 1 && first == 0)
            return;
        if (mode == 2 && second == 0)
            return;
    }
    g_debugUnitMode = (uint32_t)mode;
    Radio_PickVoice(mode, 0);
}
