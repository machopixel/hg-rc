#include "../debug/debug_select.h"
#include "../util/access.h"
#include "../debug/model_add.h"
#include "../debug/debug_fix.h"
#include "../debug/mono_clear.h"
#include "../gear/group_renumber.h"
#include "../debug/unit_handle.h"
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
#include "../ai/group_order.h"
#include "mission_reset.h"

// FUNCTION: HGSIM 0x10010f70
void __cdecl Mission_ResetSides(void)
{
    int i;

    if (g_monoEnabled != 0)
        Mono_Clear();
    for (i = 0; i < g_missions.sideCount; i++) {
        Group_Renumber(i);
        Group_OrderNone((uint32_t)i);
    }
}
