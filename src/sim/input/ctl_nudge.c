#include "../ai/audio_mission.h"
#include "../ai/hudobj_fill.h"
#include "../debug/debug_fix.h"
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
#include "ctl_nudge.h"
#include "ctl_nudge_2.h"

// FUNCTION: HGSIM 0x100144bb
float __cdecl Ctl_NudgeSmall(const void *unused, float f, int n)
{
    float x = (float)((double)f / (double)3840.0f);

    (void)unused;
    return Ctl_NudgeClamped(x, (int)((uint32_t)n << 1), 1);
}
