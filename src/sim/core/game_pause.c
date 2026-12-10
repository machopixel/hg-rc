#include "game_pause.h"
#include "../ai/audio_mission.h"
#include "../util/access.h"
#include "../libm/hg_math.h"
#include "core.h"
#include "../data/netgame.h"
#include "../sound/audio_mission.h"

// FUNCTION: HGSIM 0x1008b8de
void __cdecl Game_PauseTimers(void)
{
    if (g_netRole == 0) {
        Timer_Pause((unsigned short)(0x80), (short)(1));
        Audio_MissionPause();
    }
}
