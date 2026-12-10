#include "../debug/debug_fix.h"
#include "../util/access.h"
#include "../debug/model_add.h"
#include "../data/missions.h"
#include "../data/groups.h"
#include "../data/hud.h"
#include "../data/game9.h"
#include "mission_clear_3.h"

// FUNCTION: HGSIM 0x100107ce
void __cdecl Mission_ClearRow(int arg)
{
    if (arg != 0) {
        g_missions.sides[g_ownSide].rows[arg].type = 0x10000;
    }
}
