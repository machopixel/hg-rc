#include "game_resume.h"
#include "core.h"
#include "../sound/music_resume.h"
#include "../util/access.h"
#include "../data/netgame.h"

// FUNCTION: HGSIM 0x1008b900
void __cdecl Game_ResumeTimers(void)
{
    if (g_netRole == 0) {
        Timer_Pause(0x80, 0);
        Music_ResumeCall();
    }
}
