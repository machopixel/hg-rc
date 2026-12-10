#include "../misc/menu_key.h"
#include "../data/menus.h"
#include "../data/gameconfig.h"
#include "../data/units.h"
#include "../world/node_free.h"
#include "../weapon/obj_box.h"
#include "../gear/gear_eject.h"
#include "../input/input_setup.h"
#include "../util/access.h"
#include "../data/menu.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "menu_key.h"
#include "screen_free.h"

// FUNCTION: HGSIM 0x1003ce98
void __cdecl Menu_KeyMatches(const void *a, const void *b, int value, uint32_t d, uint32_t e, Menu *obj)
{
    int matchGlobal, matchObj;

    (void)a;
    (void)b;
    (void)d;
    (void)e;
    if (obj == 0)
        return;
    matchGlobal = value == (int)(((u32a)g_screenKeys.last) - 0x31u);
    matchObj = value == obj->selected.s32;   /* obj is the menu (Menu +0x10) */
    if ((matchObj && ((u32a)g_screenKeys.last) == 0xd) || matchGlobal) {
        g_objectiveEnd = 1;
        GAMECFG->at001 = 0;
        Gear_Eject((void *)(uintptr_t)UNIT(g_playerSelf)->gearRec, 0);
        Screen_FreeKeys();
    }
}
