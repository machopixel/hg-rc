#include "../ai/unit_has.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/missions.h"
#include "../data/hud.h"
#include "mission_clear_2.h"

// FUNCTION: HGSIM 0x1001083a
void __cdecl Mission_ClearRowB(int index)
{
    if (index != 0)
        g_missions.sides[g_ownSide].rows[index].type = 0x10000;
}
