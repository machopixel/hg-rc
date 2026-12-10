#include "../ai/mission_clear.h"
#include "../util/access.h"
#include "../data/missions.h"
#include "../data/hud.h"
#include "mission_clear.h"

// FUNCTION: HGSIM 0x10010804
void __cdecl Mission_ClearObjective(int n)
{
    if (n == 0)
        return;
    g_missions.sides[g_ownSide].rows[n].type = 0x10000;
}

// FUNCTION: HGSIM 0x10016a4a
int __cdecl Side_Other(int v)
{
    if (v == 1)
        return 2;
    if (v == 2)
        return 1;
    return 0;
}
