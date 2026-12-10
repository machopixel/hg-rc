#include "../world/node_set_3.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../data/scenenode.h"
#include "../world/node_last.h"
#include "../world/attach_list.h"
#include "../fx/node_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../view/view.h"
#include "../world/cell_insert.h"
#include "../gear/heap_alloc.h"
#include "../world/model_point.h"
#include "../world/model_level.h"
#include "../world/collide_nearest.h"
#include "../world/slot_delete.h"
#include "../util/vec_normalise.h"
#include "../world/cell_relink.h"
#include "../world/str_compare.h"
#include "../hud/render_submit.h"
#include "../crt/hg_winheap.h"
#include "../world/matrix_to.h"
#include "../view/camera_mode.h"
#include "../world/node_turn.h"
#include "../data/scene.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "control_reset.h"
#include "../util/value_move_2.h"


// FUNCTION: HGSIM 0x100a8c24
void __cdecl Control_Reset(GearPtr obj)
{
    if (obj == 0)
        return;
    obj->heat.u32 = 0;
    (void)((double)Value_MoveTimed((uint32_t *)(GADDR(obj, ramp04))));
    (void)((double)Value_MoveTimed((uint32_t *)(GADDR(obj, ramp14))));
    if (obj->at490 != 0)
        Node_SetRotation(obj->at490, obj->ramp14.value.u32, 0, 0, 0);
    if (obj->at48c != 0) {
        (obj->unit)->at070.u32 = 0;
        (obj->unit)->at074.u32 = obj->ramp04.value.u32;
        (obj->unit)->at078 = 0;
        Node_SetRotation(obj->at48c, (obj->unit)->at070.u32, (obj->unit)->at074.u32, (obj->unit)->at078, 0);
    }
    Node_Update((obj->unit)->node);
}
