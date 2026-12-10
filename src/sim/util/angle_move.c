#include "../gfx/resource_load.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../view/camera_ground.h"
#include "../view/camera_mode.h"
#include "../misc/fns.h"
#include "../net/net_dp.h"
#include "../world/node_set_3.h"
#include "../world/str_compare.h"
#include "../net/net_send.h"
#include "../ai/unit_pick.h"
#include "../hud/hud_draw_9.h"
#include "../weapon/damage_part.h"
#include "../data/camera.h"
#include "../data/input.h"
#include "../world/bits_of.h"
#include "../data/netconst.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "angle_move.h"

// FUNCTION: HGSIM 0x10047cf2
float __cdecl Angle_MoveTimed(void *rec)
{
    WrapRamp *obj = (WrapRamp *)rec;
    float half = (float)((double)CAMERA_F(obj->wrap) / (double)g_netTwoB);
    float diff = (float)((double)CAMERA_F(obj->ramp.target) - (double)CAMERA_F(obj->ramp.value));
    double m = W7M_FMOD((double)diff, (double)CAMERA_F(obj->wrap));
    float step;
    int set;

    diff = (float)m;
    if (m > (double)half)
        diff = (float)((double)diff - (double)CAMERA_F(obj->wrap));
    else if (-(double)half > (double)diff)
        diff = (float)((double)diff + (double)CAMERA_F(obj->wrap));
    step = (float)((double)(int32_t)(g_simTime - obj->ramp.start) * (double)diff / (double)obj->ramp.duration);
    if ((W7m_Bits(diff) & 0x80000000u) != 0 && !(step > diff))
        set = 1;
    else if (!(diff > g_netTinyC))
        set = 0;
    else
        set = step >= diff;
    if (set)
        obj->ramp.value = obj->ramp.target;
    else
        CAMERA_F(obj->ramp.value) = (float)((double)CAMERA_F(obj->ramp.value) + (double)step);
    CAMERA_F(obj->ramp.value) = (float)W7M_FMOD((double)CAMERA_F(obj->ramp.value), (double)CAMERA_F(obj->wrap));
    obj->ramp.start = g_simTime;
    return CAMERA_F(obj->ramp.value);
}
