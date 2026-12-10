#include "../ai/audio_mission.h"
#include "../ai/hudobj_fill.h"
#include "../debug/debug_fix.h"
#include "music_resume.h"
#include "../gear/model_set.h"
#include "../world/model_get.h"
#include "../misc/fx_spawn.h"
#include "../util/access.h"
#include "../ai/menu_set.h"
#include "menu_set.h"
#include "../ai/radio_expire.h"
#include "../ai/ai_state_2.h"
#include "../misc/menu_key.h"
#include "../data/mono.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "audio_mission.h"
#include "radio_free_2.h"
#include "sound_build.h"
#include "sound_clear.h"
#include "sound_init.h"
#include "sound_touch.h"

// FUNCTION: HGSIM 0x1001f415
int __cdecl Audio_MissionStart(int a)
{
    Sound_Init(0xb, a);
    /* the CD open (Cd_Open 0x1009e1ef) without a CD, which is all the game has now (no CD audio): it only cleared these
       two */
    g_resetWordA = 0;
    g_resetWordB = 0;
    Sound_ClearNames();
    Sound_BuildNameTable();
    g_recordsNext = (int32_t)(u32a)(g_simTime + 0x389);
    return 1;
}

// FUNCTION: HGSIM 0x1001f4ba
void __cdecl Audio_MissionPause(void)
{
    Sound_TouchStates();
    Radio_FreeAll();
    Music_PauseCd();
}
