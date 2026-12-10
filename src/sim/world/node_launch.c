#include "../render/archive_item.h"
#include "../data/mesh.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../gear/camera_set.h"
#include "node_clear.h"
#include "node_world.h"
#include "node_set.h"
#include "node_set_2.h"
#include "node_set_3.h"
#include "../util/access.h"
#include "../util/util.h"
#include "bits_of.h"
#include "../gear/model_set.h"
#include "../debug/model_add.h"
#include "../gear/model_new.h"
#include "../ai/cache_clear.h"
#include "obj_height.h"
#include "collide_segment.h"
#include "../view/camera_ground.h"
#include "../weapon/gear_explode.h"
#include "../gear/gear_defs.h"
#include "slot_delete.h"
#include "../ai/unit_pick.h"
#include "../weapon/blast_damage.h"
#include "../hud/pane_draw.h"
#include "../ai/ai_state_2.h"
#include "../weapon/weapon_fire.h"
#include "../data/scene.h"
#include "../data/renderconst.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records10.h"
#include "../fx/effectslot_start.h"
#include "../gear/model_add.h"
#include "../gear/model_set_3.h"
#include "../gear/model_update.h"
#include "cell_file.h"
#include "node_launch.h"

// FUNCTION: HGSIM 0x100ab054
void __cdecl Node_LaunchKey(NodePtr node, uint32_t key)
{
    if (node == 0)
        return;
    Node_LaunchKey(node->next, key);
    if (node->object != 0 && node->object->key == key) {
        Obj_ReleaseTree(node->firstChild, ObjectDoneRt_Of(RT_Slot_DeleteObjects), (int)key);
        Fade_Start(node, ObjectDoneRt_Of(RT_Slot_DeleteObjects), (int)key);
        return;
    }
    Node_LaunchKey(node->firstChild, key);
}

// FUNCTION: HGSIM 0x100abcb3
void __cdecl Shadow_Build(void)
{
    MdlPtr obj;
    ModelPoly *poly;
    NodePtr node;
    uint16_t id;
    uint16_t i;
    int full = 0;

    g_attachList.last = 0;
    g_attachList.first = g_attachList.last;
    g_attachList.markB = 0;
    g_attachList.markA = g_attachList.markB;
    g_attachList.markC = 0;
    for (i = 0; i < 0x40 && full == 0; i++) {
        obj = Model_NewBlockRecord(4, 1);
        if (obj == 0) {
            full = 1;
            continue;
        }
        g_listCount = g_listCount + 1;
        id = (uint16_t)(i | 0x9000);
        /* the four corners (-1000, 0, 1000), (-1000, 0, -1000), (1000, 0, -1000), (1000, 0, 1000) */
        Model_AddPoint(obj, 0xc47a0000u, 0, 0x447a0000u, 0, 0, 0, 0, 0, 0, 0x3f800000u, 0);
        Model_AddPoint(obj, 0xc47a0000u, 0, 0xc47a0000u, 0, 0, 0, 0, 0, 0, 0x3f800000u, 0);
        Model_AddPoint(obj, 0x447a0000u, 0, 0xc47a0000u, 0, 0, 0, 0, 0, 0, 0x3f800000u, 0);
        Model_AddPoint(obj, 0x447a0000u, 0, 0x447a0000u, 0, 0, 0, 0, 0, 0, 0x3f800000u, 0);
        poly = Model_AddFace(obj, id);
        poly->worldNormal[1].u32 = 0x3f800000u;
        poly->normal[1].u32 = 0x3f800000u;
        poly->worldNormal[0].u32 = 0;
        poly->normal[0].u32 = 0;
        poly->worldNormal[2].u32 = 0;
        poly->normal[2].u32 = 0;
        Model_AddByte(obj, poly, 0);
        Model_AddByte(obj, poly, 1);
        Model_AddByte(obj, poly, 2);
        Model_AddByte(obj, poly, 3);
        node = Node_New(0, 0xc);
        Node_SetObject(node, obj);
        Model_SetOwner(obj, node);
        Model_SetFlags2(obj, 0);
        Model_UpdateCentre(obj);
        Node_SetLocalPosition(node, 0, 0, 0);
        Node_UpdateTree(node);
        Cell_FileObject(obj);
        Node_UnlinkTree(node);
        Node_UnlinkCellsTree(node);
        Model_SetMaskWord(obj, 0);
        g_attachList.indexes[i] = i;
        g_listItems[i].index = i;
        g_listItems[i].node = node;
        g_listItems[i].prev = 0;
        g_listItems[i].next = 0;
        g_listItems[i].source = 0;
        g_listItems[i].kind = 0;
    }
    g_attachList.current = g_listCount - 1;
}
