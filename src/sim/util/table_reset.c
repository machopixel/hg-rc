#include "../ai/unit_can.h"
#include "../ai/group_profile.h"
#include "access.h"
#include "../data/hud.h"
#include "../data/records10.h"
#include "table_reset.h"

// FUNCTION: HGSIM 0x10015bc9
int __cdecl Table_ResetSets(void)
{
    int i;

    g_tableValues[0] = 0;
    for (i = 0; i < 12; i++)
        g_tableValues[1 + i] = g_tableDefaults[i];
    return 1;
}
