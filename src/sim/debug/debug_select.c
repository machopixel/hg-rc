#include "debug_select.h"
#include "../util/access.h"
#include "model_add.h"
#include "debug_fix.h"
#include "mono_clear.h"
#include "../gear/group_renumber.h"
#include "unit_handle.h"
#include "../ai/menu_set.h"
#include "../sound/menu_set.h"
#include "../ai/group_set.h"
#include "../data/missions.h"
#include "../data/hud.h"
#include "../data/mono.h"
#include "../data/records10.h"
#include "../ai/group_renumber.h"
#include "../ai/group_try.h"
#include "../ai/unit_handle.h"
#include "../menu/menu_fill.h"
#include "../menu/menu_set_5.h"
#include "../ai/unit_slot.h"

typedef uint32_t(__cdecl *Fn1005264d)(uint32_t a, uint32_t b);
typedef int(__cdecl *Fn10016117)(uint32_t a, uint32_t b);

// FUNCTION: HGSIM 0x10010acd
int __cdecl Debug_SelectSlot4b(void)
{
    int result = Unit_SlotUsable(4);

    if (result != 0)
        result = Unit_HandleSelection(4, (int16_t)(2));
    return result;
}

// FUNCTION: HGSIM 0x10010b0b
int __cdecl Debug_UnitMode4(void)
{
    int mode = Debug_FixUnitMode((int)g_debugUnitMode);

    if (mode >= 0)
        Menu_SetState47(mode, 0);  /* void; the original returns what it leaves in eax, which its only caller
                                   (0x10049d57) ignores */
    return mode;
}
