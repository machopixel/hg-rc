#include "../world/node_set_3.h"
#include "../data/mesh.h"
#include "../data/modelobject.h"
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
#include "render_submit.h"
#include "scene_draw.h"


// FUNCTION: HGSIM 0x100ad87d
void __cdecl Scene_DrawNode(void *ctx, NodePtr node)
{
    MeshBlock *mesh; MdlPtr obj;
    NodePtr child;
    int count, i;

    if (node == 0 || ctx == 0 || node->object == 0)
        return;
    obj = node->object;
    mesh = obj->block;
    if (obj->at09c.u32 != obj->block->stamp)
        Node_TransformMesh(obj);
    count = mesh->polyCount.s16;
    if ((node->object->flags2 & 0x70) == 0) {
        for (i = 0; i < count; i++)
            Render_DrawPartFog(ctx, &MESH_POLYS(mesh)[i]);
    }
    if (node->firstChild != 0) {
        for (child = node->firstChild; child != 0; child = child->next)
            Scene_DrawNode(ctx, child);
    }
}
