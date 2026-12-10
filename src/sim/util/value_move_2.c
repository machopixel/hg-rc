#include "../view/camera_mode.h"
#include "../world/bits_of.h"
#include "../data/units.h"
#include "../view/camera_reset.h"
#include "../view/camera_path.h"
#include "../view/camera_path_2.h"
#include "../view/camera_ground.h"
#include "../misc/fns_1004.h"
#include "../ai/clock_aux.h"
#include "../core/clock_reset.h"
#include "../gear/sound_play.h"
#include "../net/hud_save.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../view/mat3x4_invert.h"
#include "access.h"
#include "../net/net_send.h"
#include "../world/collide_segment.h"
#include "../ai/entry_collect.h"
#include "../world/keyboard_flush.h"
#include "../data/camera.h"
#include "../data/debug.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "value_move_2.h"

// FUNCTION: HGSIM 0x10047bcd
float __cdecl Value_MoveTimed(void *obj)
{
    Ramp *r = (Ramp *)obj;
    float delta = Float_OfBits(r->target) - Float_OfBits(r->value);   /* the ramp's words hold floats */
    float step;

    if (!(W6E_CALL_100fcb70((double)Float_OfBits(r->target) - (double)Float_OfBits(r->value)) >= (double)1.0e-7f)) {
        r->value = r->target;
    } else {
        step = (float)((double)(int32_t)(g_simTime - r->start) * (double)delta / (double)r->duration);
        if ((W6e_Bits(delta) & 0x80000000u) != 0 && !(step > delta))
            r->value = r->target;
        else if (!(delta > 1.0e-7f) || !(step >= delta))
            r->value = Bits_OfFloat(Float_OfBits(r->value) + step);
        else
            r->value = r->target;
    }
    r->start = g_simTime;
    return Float_OfBits(r->value);
}
