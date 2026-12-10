#include "../misc/plugin_load.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../misc/fns.h"
#include "../world/grid_free.h"
#include "../ai/entry_collect.h"
#include "model_point.h"
#include "sound_pan.h"
#include "../world/hudobj_hide.h"
#include "../net/net_send.h"
#include "../world/node_find.h"
#include "../world/node_world.h"
#include "../world/node_set_3.h"
#include "../world/camera_load.h"
#include "../world/cell_insert.h"
#include "heap_alloc.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../data/modelentry.h"
#include "../world/grid_quad.h"
#include "obj_tree.h"
#include "gear_100a.h"
#include "../data/wtb.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "gear_set.h"
#include "../world/obj_tree_2.h"

// FUNCTION: HGSIM 0x1003ad51
int __cdecl Gear_SetLod(uint32_t unit, int slot)
{
    int result = 1;
    ModelEntry *e;
    NodePtr obj;
    int i, k;

    if (slot == -1)
        return 1;
    g_modelOwner.set = 1;
    g_modelOwner.kind = 0x100;
    g_modelOwner.key = unit;
    for (i = 0; i < g_entryCount; i++) {
        MdlPtr item;

        e = MENTRY_AT(i);
        if (e->key.u32 != unit)
            continue;
        if ((UNIT(e->key.u32)->flags.s16 & 2) != 0 && e->word.u32 == 0) {
            for (k = 0; k < 4; k++)
                if (e->objects[k] != 0)
                    Cell_Unlink(e->objects[k]);
        } else if (Slot_LoadModel(i, slot, 0) == 0) {
            result = 0;
        }
        item = e->objects[slot];
        if (item != 0) {
            NodePtr view = item->owner;

            if (e->word.u32 == 0 && view->parent != 0)
                Cell_Hide(item);
        }
    }
    obj = UNIT(unit)->node;
    if (obj != 0 && obj->object != 0)
        Obj_UpdateBounds(obj->object);
    g_modelOwner.set = 0;
    return result;
}
