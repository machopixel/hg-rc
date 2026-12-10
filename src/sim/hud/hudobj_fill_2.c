#include "../sound/mono_clear.h"
#include "../data/menus.h"
#include "../ai/hudobj_fill.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/debug.h"
#include "../data/records10.h"
#include "hudobj_fill.h"
#include "hudobj_fill_2.h"

// FUNCTION: HGSIM 0x1000fee8
int __cdecl HudObj_FillAll(const void *a, void *b)
{
    (void)a;
    if (b == 0)
        return 0;
    HudObj_FillFirst(b, MENU_ITEMS((Menu *)b)[0].option);
    HudObj_FillSecond(b, MENU_ITEMS((Menu *)b)[2].option);
    HudObj_FillThird(b, MENU_ITEMS((Menu *)b)[4].option);
    return 1;
}
