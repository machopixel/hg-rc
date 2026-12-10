#include <string.h>
#include "../data/formation.h"
#include "group_profile.h"
#include "../misc/fns_1004.h"
#include "../util/access.h"
#include "../data/groups.h"
#include "../data/input.h"
#include "../data/pool.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "group_leader_3.h"

// FUNCTION: HGSIM 0x10052530
void __cdecl Group_ResetAll(void)
{
    uint32_t i;

    for (i = 0; i < 0x10; i++) {
        g_groups[i].leader = 0;
        g_groups[i].profile = 0;
        g_groups[i].hasExtra = 0;
        memcpy(FORMATION(i), FORM_PROFILE(0), sizeof(Formation));
    }
}

// FUNCTION: HGSIM 0x10052632
uint32_t __cdecl Group_Profile(int32_t n)
{
    if (n >= 0x10)
        return 0;
    return g_groups[n].profile;
}

// FUNCTION: HGSIM 0x10052c60
int __cdecl Unit_SameSide(int a, int b)
{
    int first = Unit_SideOf(a);

    return first == Unit_SideOf(b);
}
