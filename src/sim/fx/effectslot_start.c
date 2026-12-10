#include "../world/collide_segment.h"
#include "../data/fadeslot.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/targetrecord.h"
#include "../hud/hudobj_set.h"
#include "../world/slot_delete.h"
#include "../world/node_delete.h"
#include "shot_unwatch.h"
#include "../files/res_collect.h"
#include "../world/debris_find.h"
#include "../world/collide_nearest.h"
#include "../world/obj_bounds.h"
#include "../gear/sound_pan.h"
#include "../world/entry_find.h"
#include "../misc/fns_1004.h"
#include "../world/hud_shake.h"
#include "../weapon/gear_explode.h"
#include "../net/hud_save.h"
#include "../gear/gear_defs.h"
#include "../world/node_clear.h"
#include "node_set.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "../world/node_set_3.h"
#include "../ai/target_mark.h"
#include "../files/crt_str.h"
#include "../view/view.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../files/crt_f.h"
#include "../ai/unit_pick.h"
#include "../world/node_hide.h"
#include "../world/grid_tree.h"
#include "../gear/gear_100a.h"
#include "../hud/cache_load.h"
#include "../world/keyboard_flush.h"
#include "../data/collide.h"
#include "../data/effects.h"
#include "../data/shots.h"
#include "../data/menu.h"
#include "../data/radio.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "debris_alloc.h"
#include "debris_launch.h"
#include "effectslot_start.h"
#include "../gear/model_set_3.h"

// FUNCTION: HGSIM 0x10025c8c
void __cdecl EffectSlot_StartIdle(uint32_t a, uint32_t b, uint32_t c, int limit)
{
    int started = 0, i;

    if (limit == 0)
        limit = 0x100;
    for (i = 0; i < 0x100 && started < limit; i++) {
        EffectSlot *e = &g_effectSlots[i];
        NodePtr obj;
        int slot;

        if (e->active != 0 || e->code != 0xb || e->object == 0)
            continue;
        obj = e->object;
        slot = Debris_Alloc(obj, 1);
        if (slot == -1)
            continue;
        e->active = 1;
        e->timer = g_effectDefs[11].life;
        Node_SetLocalPosition(NPTR(obj), a, b, c);
        Debris_RandomVelocity(slot);
        Node_RelinkMovedTree(NPTR(obj));
        Node_Update(NPTR(obj));
        started++;
    }
}

// FUNCTION: HGSIM 0x10028d9f
void __cdecl Fade_Start(NodePtr obj, ObjectDoneRt done, int flag)
{
    int now = 0, i, slot;
    FadeSlot *e;

    if (obj == 0 || obj->object == 0)
        return;
    if (obj->name != 0 && U32(obj->name, 0) == g_tagPofChunk)
        return;
    if ((obj->object->flags2 & 0xf0) == 0x70 || (flag != 0 && obj->object->key == 0)) {
        Model_SetFlags2(obj->object, 0x50);
        now = 1;
    }
    for (i = 0; i < 0x80; i++) {
        if (FADESLOT(i)->inUse == 0)
            break;
    }
    if (i == 0x80 || now != 0) {
        Node_Detach(obj);
        Obj_Release(obj, done);
        return;
    }
    e = FADESLOT(i);
    slot = Debris_Alloc(obj, 2);
    if (slot < 0) {
        Obj_Release(obj, done);
        return;
    }
    e->inUse = 1;
    e->node = obj;
    e->done = done.id;
    e->start = g_simTime;
    e->scale.u32 = 0x41800000u;          /* 16.0 */
    Node_ClearFlagsTree(obj, 0x300);
    Node_SetFlagsTree(obj, 0x50);
    Node_SetKeyTree(obj, (uint32_t)i);
    Debris_RandomVelocity(slot);
}
