#include "../ai/entry_collect.h"
#include "../data/slotimage.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../util/util.h"
#include "../view/camera_ground.h"
#include "../view/camera_mode.h"
#include "../gear/camera_set.h"
#include "node_world.h"
#include "node_set.h"
#include "node_set_2.h"
#include "../fx/vec_length.h"
#include "../hud/camera_pop.h"
#include "../gear/gear_defs.h"
#include "../weapon/gear_explode.h"
#include "../gear/input_release.h"
#include "../gear/screen_alloc.h"
#include "../misc/menu_key.h"
#include "../gear/sound_pan.h"
#include "collide_nearest.h"
#include "../net/net_send.h"
#include "node_find.h"
#include "../ai/unit_pick.h"
#include "../misc/plugin_load.h"
#include "../gear/obj_tree.h"
#include "../data/missions.h"
#include "../data/netgame.h"
#include "../data/readout.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/consts10.h"
#include "../data/strings10.h"
#include "../gear/model_set_3.h"
#include "../sound/sound_pan.h"
#include "../util/vec_length_2.h"
#include "../weapon/weapon_clear.h"
#include "node_move.h"
#include "part_attach.h"
#include "part_find.h"
#include "part_find_2.h"
#include "part_near.h"
static const char g_strWRFC[4] = "WRF";  /* WRF (was 0x1013a530) */
static const char g_strWBZC[4] = "WBZ";  /* WBZ (was 0x1013a534) */
static const char g_strAFXHDWPS[12] = "AFXHDWPS";  /* AFXHDWPS (was 0x1013a538) */
static const float g_stateKThousand = 1000.0f;  /* (was 0x10111334) */

// FUNCTION: HGSIM 0x10038dd3
void __cdecl Part_Find(void **data, NodePtr *a, NodePtr *b, GearPtr obj, int32_t key, int skip)
{
    uint32_t pos[3];
    SlotImage *e;

    Node_GetPosition((obj->unit)->node, &pos[0], &pos[1], &pos[2]);
    e = g_partList.list;
    *b = 0;
    if (e != 0 && skip != 0)
        e = e->next;
    for (; e != 0; e = e->next) {
        if (key == -1) {
            double dist = Vec_LengthDouble((float)((double)W7m_Float(pos[0]) - (double)e->pos[0].f32),
                                       (float)((double)W7m_Float(pos[1]) - (double)e->pos[1].f32),
                                       (float)((double)W7m_Float(pos[2]) - (double)e->pos[2].f32));

            if (dist >= (double)g_stateKThousand)
                continue;
        } else if (e->slot.at118.s32 != key) {
            continue;
        }
        *a = e->value;
        *b = e->key;
        *data = &e->slot;
        return;
    }
}

// FUNCTION: HGSIM 0x100386d5
int __cdecl Part_FindHardpoint(GearPtr obj, int32_t id, int place)
{
    NodePtr node;
    NodePtr value = 0;
    WSlotPtr rec;
    int again = 0;
    void *root = (obj->unit)->node;

    if (obj->at490 == 0)
        return 0;
    node = Node_FindByNameNoCase(root, (g_strWRFC));        /* "WRF" */
    if (node == 0)
        node = Node_FindByNameNoCase(root, (g_strWBZC));    /* "WBZ" */
    if (node == 0)
        return 0;
    rec = WSLOT_AT(obj->slots, obj->at5fb.u32);
    if (id != -1 && rec->at118.s32 != id)
        return 0;
    if (place != 0) {
        uint32_t pos[3];
        float h;

        Node_PublishLevel((obj->unit)->node, 10, &value, &node);
        Node_GetPosition(NPTR(node), &pos[0], &pos[1], &pos[2]);
        h = (float)Cell_TestPoint(W7m_Float(pos[0]), W7m_Float(pos[1]), W7m_Float(pos[2]));
        Node_MoveLocal(NPTR(node), 0.0f, (float)((double)h - (double)W7m_Float(pos[1])), 0.0f);
        Node_Update(NPTR(node));
    } else {
        value = node->parent;
    }
    Model_SetFlags2(node->object, 0x800);
    if (node == 0 || value == 0)
        return 0;
    if (id == -1 && Part_NearUnit(obj, -1) != 0 && place != 0)
        again = 1;
    Part_FindOrAdd(value, node, obj, rec);
    obj->animKind = 0;
    Weapon_ClearSlot(obj);
    Sound_PlayNamedSlot((g_strAFXHDWPS), 0, 0, 5, 0x50);       /* "AFXHDWPS" */
    if (g_netActive != 0 && place != 0 &&
        ((obj->unit)->number.u32 == g_playerSelf || ((obj->unit)->driver.u32 == 3 && (obj->unit)->owner.u32 == g_playerSelf)))
        Net_SendTwoBytesDword((int)(obj->unit)->number.u32, place, rec->at118.u32);
    if (again != 0)
        Part_Attach(GPTR(obj), -1, 1);
    return 1;
}
