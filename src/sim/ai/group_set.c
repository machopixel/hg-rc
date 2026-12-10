#include "group_set.h"
#include "../data/scenenode.h"
#include "../data/formation.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../weapon/cache_use.h"
#include "../data/groups.h"
#include "../data/hud.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "../sound/radio_ack.h"

// FUNCTION: HGSIM 0x1005264d
void __cdecl Group_SetProfile(int a, int b)
{
    int k;

    if (a >= 0x10 || b >= 0x20)
        return;
    if (a == (int)g_ownSide)
        Radio_Ack(b);
    g_groups[a].profile = (uint32_t)b;
    for (k = 0; k < 0x1d; k++)
        ((u32a *)(void *)FORMATION(a))[k] = ((u32a *)(void *)FORM_PROFILE(b))[k];
}
