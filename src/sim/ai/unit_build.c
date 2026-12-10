#include "../hud/hud_draw_9.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../gear/gear_close.h"
#include "../hud/hud_radar.h"
#include "../gear/sound_pan.h"
#include "image_free.h"
#include "../world/collide_nearest.h"
#include "../world/obj_bounds.h"
#include "entry_collect.h"
#include "../gear/gear_defs.h"
#include "../fx/vec_length.h"
#include "../world/node_next.h"
#include "../files/draw_alloc.h"
#include "../world/node_set_2.h"
#include "../world/node_turn.h"
#include "target_step.h"
#include "ai_entry.h"
#include "../world/str_compare.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../gear/flashtext_start.h"
#include "../weapon/damage_part.h"
#include "hud_draw.h"
#include "../data/keys.h"
#include "../data/range.h"
#include "../data/view.h"
#include "../data/collide.h"
#include "../data/readout.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../fx/debris_alloc.h"
#include "../fx/debris_launch.h"
#include "../gear/gear_break.h"
#include "../misc/flashtext_start.h"
#include "../misc/misc_stubs.h"
#include "../sound/sound_pan.h"
#include "../util/vec_length.h"
#include "../world/node_first.h"
#include "../world/obj_tree_3.h"
#include "../world/world_cells.h"
#include "unit_build.h"
#include "../world/obj_push.h"
static const float g_viewK50 = 50.0f;  /* (was 0x1012b6a0) */

// FUNCTION: HGSIM 0x1006d911
void __cdecl Unit_BuildBox(UnitPtr obj)
{
    NodePtr node = obj->node;
    float box[6];

    Node_SetLocalPosition(node, 0, 0, 0);
    Node_SetRotation(node, 0, 0, 0, 1);
    Node_UpdateWorld(node);
    if (Node_TreeBounds(node, &box[0], &box[1], &box[2], &box[3], &box[4], &box[5]) != 0) {
        obj->box[0] = (float)((double)box[0] - (double)g_viewK50);
        obj->box[1] = (float)((double)box[1] + (double)g_viewK50);
        obj->box[2] = (float)((double)box[2] - (double)g_viewK50);
        obj->box[3] = (float)((double)box[3] + (double)g_viewK50);
        obj->box[4] = (float)((double)box[4] - (double)g_viewK50);
        obj->box[5] = (float)((double)box[5] + (double)g_viewK50);
    }
    Node_SetRotation(node, obj->at064.u32, obj->heading.u32, obj->at06c.u32, 1);
    Node_SetLocalPosition(node, obj->posX.u32, obj->posY.u32, obj->posZ.u32);
    Node_UpdateWorld(node);
}
