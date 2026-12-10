#include "collide_segment.h"
#include "../data/scenenode.h"
#include "../data/modelobject.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/targetrecord.h"
#include "../hud/hudobj_set.h"
#include "slot_delete.h"
#include "node_delete.h"
#include "../fx/shot_unwatch.h"
#include "../files/res_collect.h"
#include "debris_find.h"
#include "collide_nearest.h"
#include "obj_bounds.h"
#include "../gear/sound_pan.h"
#include "entry_find.h"
#include "../misc/fns_1004.h"
#include "hud_shake.h"
#include "../weapon/gear_explode.h"
#include "../net/hud_save.h"
#include "../gear/gear_defs.h"
#include "node_clear.h"
#include "../fx/node_set.h"
#include "node_set.h"
#include "node_set_2.h"
#include "node_set_3.h"
#include "../ai/target_mark.h"
#include "../files/crt_str.h"
#include "../view/view.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../files/crt_f.h"
#include "../ai/unit_pick.h"
#include "node_hide.h"
#include "grid_tree.h"
#include "../gear/gear_100a.h"
#include "../hud/cache_load.h"
#include "keyboard_flush.h"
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
#include "../crt/crt_str_2.h"
#include "../fx/debris_find.h"
#include "../gear/gear_explode.h"
#include "../hud/hud_shake.h"
#include "../sound/sound_pan.h"
static const char g_strWRF[4] = "WRF";  /* WRF (was 0x101352ec) */
static const char g_strWBZ[4] = "WBZ";  /* WBZ (was 0x101352f0) */
static const char g_soundAFXHDMLG[12] = "AFXHDMLG";  /* AFXHDMLG (was 0x101382a8) */
static const char g_soundAFXHDMLD[12] = "AFXHDMLD";  /* AFXHDMLD (was 0x101382b4) */

/* The "done" routines (Fade_Start's callers: Slot_DeleteObjects for a model's nodes, Node_DeleteTree for a cache entry's). */
void __cdecl Object_Done(ObjectDoneRt done, void *obj)
{
    switch (done.id) {
    case RT_Slot_DeleteObjects:
        Slot_DeleteObjects(obj);
        break;
    case RT_Node_DeleteTree:
        Node_DeleteTree(obj);
        break;
    }
}

// FUNCTION: HGSIM 0x10028fb0
void __cdecl Obj_Release(NodePtr obj, ObjectDoneRt done)
{
    int key;

    if (obj == 0)
        return;
    /* the node's name (+0x90; the port read it through a model-object cast before) */
    if (obj->name == 0
        || (Crt_StrStr(obj->name, (const char *)((uint8_t *)g_strWRF)) == 0
            && Crt_StrStr(obj->name, (const char *)((uint8_t *)g_strWBZ)) == 0)) {
        Node_Hide(obj);
        if (done.id != RT_NONE)
            Object_Done(done, obj);
    } else {
        Node_UnlinkCellsTree(obj);
        Node_Update(obj);
        Part_UpdatePosition(obj);
    }
    key = Debris_Find(obj);
    if (key != -1)
        Debris_Clear(key);
}

// FUNCTION: HGSIM 0x1002c76d
void __cdecl Collide_PlayPendingSound(GearPtr obj)
{
    if (g_collide.pendingSound != 0) {
        int r;

        g_collide.soundCount = g_collide.soundCount + 1;
        r = Rand_Mod(5);
        Hud_ShakeSound(g_collide.pendingSound + (uint32_t)r);
        g_collide.pendingSound = 0;
        if ((int32_t)g_collide.soundCount > 4)
            Gear_NetDamage(GPTR(obj));
    }
    if (g_ownMarkOn != 0) {
        if (obj->stateFlags & 0x80) {
            if (g_collide.soundedBit80 == 0 && (WSLOT_AT(obj->slots, obj->selectedSlot.u32))->state.u32 == 1
                && obj->mode.u32 == 2) {
                g_collide.soundedBit80 = 1;
                Sound_PlayNamedSlot((const char *)((uint8_t *)g_soundAFXHDMLG), 0, 0x1388, 5, 0x32);
            }
        } else {
            g_collide.soundedBit80 = 0;
            if (obj->stateFlags & 0x40) {
                if (g_collide.soundedBit40 == 0 && obj->mode.u32 == 2) {
                    g_collide.soundedBit40 = 1;
                    Sound_PlayNamedSlot((const char *)((uint8_t *)g_soundAFXHDMLD), 0, 0xffffec78u, 5, 0x32);
                }
            } else {
                g_collide.soundedBit40 = 0;
            }
        }
    }
    g_collide.lastMode = obj->mode.u32;
}

// FUNCTION: HGSIM 0x1002ff6e
uint32_t __cdecl Obj_GridSize(MdlPtr obj)
{
    uint8_t *p;

    if (obj == 0)
        return 0;
    p = obj->box;
    if (p == 0)
        return 0;
    switch (obj->at034.u32) {
    case 0:
        return 0x78;
    case 5:
        return Grid_TreeSize((void *)(p));
    default:
        return 0;
    }
}
