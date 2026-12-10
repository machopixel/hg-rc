#include "../ai/audio_mission.h"
#include "../ai/hudobj_fill.h"
#include "debug_fix.h"
#include "../sound/music_resume.h"
#include "../gear/model_set.h"
#include "../world/model_get.h"
#include "../misc/fx_spawn.h"
#include "../util/access.h"
#include "../ai/menu_set.h"
#include "../sound/menu_set.h"
#include "../ai/radio_expire.h"
#include "../ai/ai_state_2.h"
#include "../misc/menu_key.h"
#include "../data/mono.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "debug_unit_2.h"
#include "../menu/menu_set_3.h"
#include "../menu/menu_set_5.h"

// FUNCTION: HGSIM 0x10010a73
void __cdecl Debug_UnitMode2(void)
{
    int mode = Debug_FixUnitMode(((int32_t)g_debugUnitMode));

    if (mode >= 0)
        Menu_SetState22(mode, 0);
}

// FUNCTION: HGSIM 0x10010b38
void __cdecl Debug_UnitMode3(void)
{
    int mode = Debug_FixUnitMode(((int32_t)g_debugUnitMode));

    if (mode >= 0)
        Menu_SetMode3(mode, 0);
}
