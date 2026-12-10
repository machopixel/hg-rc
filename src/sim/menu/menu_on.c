#include "../world/grid_free_2.h"
#include "../data/menus.h"
#include "../data/gameconfig.h"
#include "../debug/mono_clear.h"
#include "../gear/sound_pan.h"
#include "../net/hud_save.h"
#include "../input/input_setup.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../world/hg_heap.h"
#include "../net/net_send.h"
#include "../files/crt_f.h"
#include "../world/mono_clear.h"
#include "../input/input_command.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/units.h"
#include "menu_on.h"
#include "screen_free.h"

// FUNCTION: HGSIM 0x1003ce00
void __cdecl Menu_OnKey(const void *a, const void *b, int c, uint32_t d, uint32_t e, Menu *obj)
{
    int isMinus31;
    int isOwner;
    uint32_t saved;

    if (obj == 0)
        return;
    isMinus31 = (c == (int)(((u32a)g_screenKeys.last) - 0x31u));
    isOwner = (c == obj->selected.s32);   /* obj is the menu (Menu +0x10) */
    if (!((isOwner && ((u32a)g_screenKeys.last) == 0xd) || isMinus31))
        return;
    GAMECFG->at001 = 0;
    saved = g_dayKeyHold;
    g_dayKeyHold = 0;
    Input_Command(0x76);
    g_dayKeyHold = saved;
    Screen_FreeKeys();
}
