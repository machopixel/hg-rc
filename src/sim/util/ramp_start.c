#include "../view/camera_ground.h"
#include "../misc/fns_1004.h"
#include "../view/camera_path.h"
#include "../ai/ai_fp.h"
#include "../ai/unit_for.h"
#include "../data/camera.h"
#include "../data/input.h"
#include "../data/netconst.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../view/state.h"
#include "../world/terrain_height.h"
#include "ramp_start.h"
static const float g_netZeroB = 0.0f;  /* (was 0x101115e4) */

// FUNCTION: HGSIM 0x10047b76
int __cdecl Ramp_Start(void *rec, uint32_t a, uint32_t b, double d)
{
    Ramp *r = (Ramp *)rec;

    r->target = a;
    r->value = b;
    r->duration = (float)(d * g_net181C);
    r->start = g_simTime;
    return r->duration > g_netTinyC;
}

// FUNCTION: HGSIM 0x10047c92
int __cdecl Value_MoveLinearLimited(void *rec, uint32_t a, uint32_t b, double d, uint32_t e)
{
    WrapRamp *r = (WrapRamp *)rec;

    r->ramp.target = a;
    r->ramp.value = b;
    r->ramp.duration = (float)(d * g_net181C);
    r->ramp.start = g_simTime;
    r->wrap = e;
    return r->ramp.duration > g_netZeroB;
}
