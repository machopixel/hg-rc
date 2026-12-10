#include "../ai/radio_expire.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../debug/debug_fix.h"
#include "../sound/menu_set.h"
#include "../ai/image_free.h"
#include "../ai/image_load.h"
#include "../sound/mono_clear.h"
#include "../menu/menu_set_2.h"
#include "../fx/fx_free.h"
#include "../world/node_find.h"
#include "../world/node_world.h"
#include "../debug/fns.h"
#include "../util/util.h"
#include "../util/x87_less.h"
#include "../view/mat3x4_invert.h"
#include "../sound/gdi_set.h"
#include "../util/access.h"
#include "../../platform/music.h"
#include "../sound/mono_show.h"
#include "../ai/unit_pick.h"
#include "../files/camera_mode.h"
#include "../fx/fx_step.h"
#include "../ai/ai_state_2.h"
#include "../files/crt_str.h"
#include "../data/mono.h"
#include "../data/readout.h"
#include "../data/radio.h"
#include "../data/settings.h"
#include "../data/consts9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "ctl_nudge_2.h"
static const float g_unitK11520 = 11520.0f;  /* (was 0x1011114c) */

static uint32_t FloatBits(float f)
{
    union {
        float f;
        uint32_t u;
    } v;

    v.f = f;
    return v.u;
}

static float BitsFloat(uint32_t u)
{
    union {
        uint32_t u;
        float f;
    } v;

    v.u = u;
    return v.f;
}

// FUNCTION: HGSIM 0x1001448d
float __cdecl Ctl_NudgeFine(const void *unused, float f, int n)
{
    (void)unused;
    return Ctl_NudgeClamped((float)((double)f / (double)g_unitK11520), (int)((uint32_t)n << 1), 1);
}

// FUNCTION: HGSIM 0x1001655f
float __cdecl Ctl_NudgeClamped(float x, int n, int flag)
{
    double sum;
    float result;

    if (flag != 0) {
        int sign_n = n == 0 ? 0 : (n >= 0 ? 1 : -1);
        int sign_x;

        if (!(W6D_FABS((double)x) >= (double)g_unitKTiny))
            sign_x = 0;
        else
            sign_x = (FloatBits(x) & 0x80000000u) != 0 ? -1 : 1;
        if (sign_n != sign_x)
            n = (int)(0u - (uint32_t)n);
    }
    /* the upper limit is compared with the sum before it is rounded to a float, the lower one after (a NaN
     * ends at the lower limit) */
    sum = (double)n * (double)g_unitK1Point52588Em5 + (double)x;
    result = (float)sum;
    if (sum > (double)g_unitK0Point015625)
        result = BitsFloat(0x3c800000u);
    else if (X87_LessOrUnordered((double)result, (double)g_unitKMinus0Point015625))
        result = BitsFloat(0xbc800000u);
    return result;
}
