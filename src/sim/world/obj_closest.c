#include "../data/segment.h"
#include "../debug/mono_clear.h"   /* g_monoScreen */
#include "../data/modelobject.h"
#include "../data/mesh.h"
#include "../data/scenenode.h"
#include "mono_clear.h"
#include "world_reset.h"
#include "gear_copy.h"
#include "../ai/segment_compute.h"
#include "node_set.h"
#include "../util/util.h"
#include "../util/x87_less.h"
#include "../view/view.h"
#include "camera_load.h"
#include "cell_insert.h"
#include "../util/access.h"
#include "../debug/camera_update.h"
#include "../debug/frame_render.h"
#include "../render/render_draw_2.h"
#include "../view/mat3x4_invert.h"
#include "../hud/render_submit.h"
#include "../misc/plugin_load.h"
#include "keyboard_flush.h"
#include "../hud/gfx_draw_2.h"
#include "../view/detail.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/consts9.h"
#include "../data/view9.h"
#include "../gear/model_set_3.h"
#include "../util/segment_compute.h"
#include "../util/segment_copy.h"
#include "box_segment.h"
#include "../data/quadnode.h"

static float BitsFloat(uint32_t u)
{
    union {
        uint32_t u;
        float f;
    } v;

    v.u = u;
    return v.f;
}

static uint32_t FloatBits(float f)
{
    union {
        float f;
        uint32_t u;
    } v;

    v.f = f;
    return v.u;
}

// FUNCTION: HGSIM 0x10031ed3
int __cdecl Obj_ClosestHit(QuadNode *obj, MeshBlock *b, Segment *seg)
{
    Segment work;
    Segment found;
    uint32_t best = 0x7f7fc99eu;
    int i;

    Segment_Copy(&work, seg);
    for (i = 0; i < 4; i++) {
        if (Box_SegmentTest((obj->children[i]), b, &work) != 0) {
            float length = Segment_Length(&work);

            if (X87_LessOrUnordered(length, BitsFloat(best))) {
                best = FloatBits(length);
                Segment_Copy(&found, &work);
            }
            Segment_Copy(&work, seg);
        }
    }
    if (X87_LessOrUnordered(BitsFloat(best), g_shotKHuge)) {
        Segment_Copy(seg, &found);
        return 1;
    }
    return 0;
}

// FUNCTION: HGSIM 0x10034dc2
void __cdecl World_LinkCells(void)
{
    uint32_t k = 0;
    CellHead *cell;

    if (g_world.currentCell == 0)
        return;
    World_AllCells();
    for (cell = g_visibleCells[0]; cell != 0; cell = g_visibleCells[k]) {
        MdlPtr node;
        MdlPtr next;

        k++;
        for (node = MDLPTR(cell->objects); node != 0; node = next) {
            if ((node->flags2 & 0xf0) == 0x90) {
                g_farList = (void *)Model_Owner(node);
                Node_LinkCellsTree(NPTR(g_farList));
                next = MDLPTR(cell->objects);
            } else {
                next = MDLPTR(node->cellNext);
                if ((node->flags2 & 0xf0) == 0x70) {
                    Cell_Unlink(node);
                    Cell_Hide(node);
                }
                if (node->at034.u32 == 4)
                    Cell_Hide(node);
            }
        }
    }
}
