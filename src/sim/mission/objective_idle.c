#include "../hud/hud_restore.h"
#include "../data/missions.h"
#include "../util/access.h"
#include "../hud/hudobj.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "objective_idle.h"

// FUNCTION: HGSIM 0x100797f2
void __cdecl Objective_IdleLoop(void)
{
    int i;

    for (i = 0; i < g_missions.sideCount; i++) {
        if (g_missionSides.table[i] != 0) {
            volatile int j;

            for (j = 0; j < 0x400; j++)
                ;
        }
    }
}
