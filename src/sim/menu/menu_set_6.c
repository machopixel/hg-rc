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
#include "menu_fill.h"
#include "menu_set_5.h"
#include "menu_set_6.h"

// FUNCTION: HGSIM 0x100100a2
uint32_t __cdecl Menu_SetProfile(uint32_t a, uint32_t second)
{
    int32_t slot = (int32_t)g_ownSide;

    g_callSlotStates[0] = 0;
    Group_SetProfile(slot, (int)a);
    /* An option setter (the tables at 0x1012e1ac..): the menu reads its result. The callee is void; what the
       original gives back is the eax it leaves: a (its second argument, loaded last on its main path), or, when it
       returns at once (slot >= 0x10 or a >= 0x20, signed), this function's own second argument, loaded into eax
       before the call. */
    return (slot >= 0x10 || (int32_t)a >= 0x20) ? second : a;
}
