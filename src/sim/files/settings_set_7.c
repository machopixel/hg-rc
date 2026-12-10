#include "../world/node_set_3.h"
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
#include "settings_set_7.h"


// FUNCTION: HGSIM 0x100a96d8
void __cdecl Settings_SetFollower(int flag)
{
    if (g_nodeRoot == 0)
        return;
    if (flag != 0)
        Node_RelinkMovedTree(g_nodeRoot);
    else
        Node_UnlinkTree(g_nodeRoot);
    Node_Update(g_nodeRoot);
    g_nodeTrack = (uint32_t)flag;
}
