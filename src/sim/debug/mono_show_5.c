#include "../ai/unit_pick.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../ai/fns_1001.h"
#include "../ai/hudobj_fill.h"
#include "../ai/image_load.h"
#include "../ai/unit_anim.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../crt/crt_f.h"
#include "../world/bits_of.h"
#include "../ai/anim_record.h"
#include "../files/crt_f.h"
#include "../ai/group_give.h"
#include "../ai/anim_step.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/consts9.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "mono_blank.h"
#include "mono_show_3.h"
#include "mono_show_5.h"
#include "mono_show_6.h"
#include "mono_show_7.h"

// FUNCTION: HGSIM 0x1001349a
void __cdecl Mono_ShowPage(void)
{
    if (g_monoShowPage == 0)
        return;
    if (g_mono.pageShown != g_mono.page) {
        g_mono.pageShown = g_mono.page;
        g_mono.listLast = 0xffffffffu;
        g_mono.listFirst = g_mono.listLast;
        g_mono.objectiveRow = 0;
        Mono_BlankRows();
    }
    if (((int32_t)g_mono.page) == -1)
        Mono_ShowOrders();
    else if (((int32_t)g_mono.page) == -2)
        Mono_ShowUnits();
    else
        Mono_ShowMissions(g_mono.page);
}
