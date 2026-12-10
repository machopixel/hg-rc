#include "../fx/fx_switch.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../weapon/damage_part.h"
#include "vec_add.h"
#include "../weapon/gear_explode.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/node_world.h"
#include "../world/node_turn.h"
#include "../render/archive_item.h"
#include "../weapon/obj_box.h"
#include "../hud/fx_draw.h"
#include "../hud/hud_draw_9.h"
#include "../gear/flashtext_start.h"
#include "../gear/gear_close_2.h"
#include "../files/crt_f.h"
#include "../hud/render_submit.h"
#include "../render/render_defs.h"
#include "../sound/mono_show.h"
#include "../gear/sound_pan.h"
#include "../fx/fx_step.h"
#include "../world/node_set_3.h"
#include "../world/node_clear.h"
#include "unit_pick.h"
#include "../misc/menu_key.h"
#include "../fx/view_request.h"
#include "../libm/hg_math.h"
#include "../../platform/damagelog.h"
#include "../world/bits_of.h"
#include "unit_move.h"
#include "../data/collide.h"
#include "../data/netgame.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../render/plugin.h"
#include "../data/consts9.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "unit_box.h"
#include "../util/mat3_orthonormalise.h"
#include "../util/vec_add.h"
#include "../world/box_near.h"

// FUNCTION: HGSIM 0x100688a3
int __cdecl Unit_BoxCollide(GearPtr obj, GearPtr ent, float x, float y, float z, float *outX,
                         float *outY, float *outZ)
{
    float p[3], q[3];
    union {
        float f;
        uint32_t u;
    } r[3];
    NodePtr node;

    if (ent == 0 || obj == 0)
        return 0;
    node = (ent->unit)->node;
    Node_GetPosition(NPTR(node), (uint32_t *)&p[0], (uint32_t *)&p[1], (uint32_t *)&p[2]);
    Node_WorldPoint(NPTR(node), (float *)&q[0], (float *)&q[1],
                 (float *)&q[2]);
    Vec_Add(x, y, z, -p[0], -p[1], -p[2], &r[0].f, &r[1].f, &r[2].f);
    Vec_RotateXYZ(r[0].f, r[1].f, r[2].f, -q[0], -q[1], -q[2], &r[0].u, &r[1].u, &r[2].u);
    return Box_NearPoint((const float *)UADDR(ent->unit, box[0]), r[0].f, r[1].f, r[2].f, Float_OfBits(obj->radius.u32), outX, outY,
                                             outZ);
}
