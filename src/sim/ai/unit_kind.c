#include "anim_step.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../files/table_find.h"
#include "unit_anim.h"
#include "../world/attach_free.h"
#include "../gear/node_rotate.h"
#include "../gear/camera_set.h"
#include "../world/node_find.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "../gear/anim_is.h"
#include "anim_record.h"
#include "../hud/render_submit.h"
#include "../fx/palette_load.h"
#include "../world/world_interp.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../data/consts9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/consts10.h"
static const float g_unitKThree = 3.0f;  /* (was 0x10111104) */
static const float g_miscK1Point2 = 1.20000005f;  /* (was 0x101110f8) */

// FUNCTION: HGSIM 0x10010fbf
float __cdecl Unit_KindSpeedScale(UnitPtr obj)
{
    float f = obj->gearRec->radius.f32;
    float v;

    /* the product of two floats is exact in double, so one rounding to float as the original's fstp */
    switch (obj->kind.u32) {
    case 3:
        v = f * g_unitKOneAndHalf;
        break;
    case 5:
    case 8:
        v = f * g_unitKTwo;
        break;
    case 10:
        v = f * g_miscK1Point2;
        break;
    default:
        v = f * g_unitKThree;
        break;
    }
    return v;
}
