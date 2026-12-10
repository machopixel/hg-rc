#include "../debug/debug_select.h"
#include "../util/access.h"
#include "../debug/model_add.h"
#include "../debug/debug_fix.h"
#include "../debug/mono_clear.h"
#include "../gear/group_renumber.h"
#include "../debug/unit_handle.h"
#include "menu_set.h"
#include "../sound/menu_set.h"
#include "group_set.h"
#include "../data/missions.h"
#include "../data/hud.h"
#include "../data/mono.h"
#include "../data/records10.h"
#include "group_renumber.h"
#include "group_try.h"
#include "unit_handle.h"
#include "../menu/menu_fill.h"
#include "../menu/menu_set_5.h"
#include "group_order.h"

// FUNCTION: HGSIM 0x1001661f
uint32_t __cdecl Group_OrderNone(uint32_t a)
{
    Group_Order((int)a, 0);    /* void; both callers (0x10010fb1, 0x1007c873) ignore the result */
    return 0;
}
