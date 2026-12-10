#include "../core/game_pause.h"
#include "../ai/audio_mission.h"
#include "access.h"
#include "../libm/hg_math.h"
#include "../core/core.h"
#include "../data/netgame.h"
#include "math_slope.h"

// FUNCTION: HGSIM 0x1008e211
int __cdecl Math_SlopeOrOne(float a, float b, float *out)
{
    /* compared at full precision; the original compares st(0) as the callee left it, before any rounding to float */
    double root = hg_fabs((double)a);
    int small = !(root >= (double)1.0e-7f);

    if (!small)
        *out = (float)((double)b / (double)a);
    return small;
}
