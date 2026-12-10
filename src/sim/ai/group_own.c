#include "unit_can.h"
#include "group_profile.h"
#include "../util/access.h"
#include "../data/hud.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x10010088
uint32_t __cdecl Group_OwnProfile(int32_t ignored)
{
    (void)ignored;
    return Group_Profile((int32_t)g_ownSide);
}

// FUNCTION: HGSIM 0x10013e0a
int __cdecl Action_EntryAlwaysTrue(UnitPtr a, void *b)
{
    (void)a;
    (void)b;
    return 1;
}
