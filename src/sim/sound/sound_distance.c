#include "../ai/ai_fire.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../hud/render_submit.h"
#include "../util/access.h"
#include "../ai/segment_compute.h"
#include "../ai/fns.h"
#include "../ai/ai_better.h"
#include "../ai/ai_pick.h"
#include "mono_show.h"
#include "../world/model_point.h"
#include <stdint.h>
#include "../ai/list_for.h"
#include "../ai/ai_target.h"
#include "../ai/audio_mission.h"
#include "../ai/radio_expire.h"
#include "../util/util.h"
#include "../ai/ai_state_2.h"
#include "../libm/hg_math.h"
#include "../data/sight.h"
#include "../data/weapons.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/consts10.h"
#include "sound_distance.h"
static const float g_miscKMinus2500 = -2500.0f;  /* (was 0x101110e4) */
static const float g_miscK50000 = 50000.0f;  /* (was 0x101110e0) */
static const float g_miscK250000 = 250000.0f;  /* (was 0x101110e8) */

// FUNCTION: HGSIM 0x1000f096
int32_t __cdecl Sound_DistanceToVolume(float d)
{
    int32_t v;

    if (d > g_miscK50000)
        return -10000;
    /* x87 at 53-bit precision: each step rounds to double, as here */
    v = Render_Ftol((double)g_miscKMinus2500 * (double)d * (double)d / (double)g_miscK250000);
    if (v > 0)
        v = 0;
    else if (v < -10000)
        v = -10000;
    return v;
}
