#include "../misc/plugin_load.h"
#include "../data/gearblock.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../misc/fns.h"
#include "grid_free.h"
#include "../ai/entry_collect.h"
#include "../gear/model_point.h"
#include "../gear/sound_pan.h"
#include "hudobj_hide.h"
#include "../net/net_send.h"
#include "node_find.h"
#include "node_world.h"
#include "node_set_3.h"
#include "camera_load.h"
#include "cell_insert.h"
#include "../gear/heap_alloc.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../data/modelentry.h"
#include "grid_quad.h"
#include "../gear/obj_tree.h"
#include "../gear/gear_100a.h"
#include "../data/wtb.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/heap_alloc_3.h"
#include "../gear/model_set_3.h"
#include "../misc/misc_misc_4.h"
#include "../sound/sound_pan.h"
#include "part_attach.h"
#include "part_find.h"
#include "slot_claim.h"
#include "slot_set.h"
#include "slot_set_2.h"
static const char g_strRAHN[8] = "RAHN";  /* RAHN (was 0x1013a544) */
static const char g_strAFXHDWPSB[12] = "AFXHDWPS";  /* AFXHDWPS (was 0x1013a54c) */

// FUNCTION: HGSIM 0x10038913
int __cdecl Part_Attach(GearPtr rec, int32_t key, int skip)
{
    void *data;         /* [ebp-0x14] */
    NodePtr node = 0;   /* [ebp-8] */
    NodePtr part = 0;   /* [ebp-4] */
    int32_t slot;

    if (rec->atc45 != 0)
        return 0;
    Part_Find(&data, &node, &part, rec, key, skip);
    if (part == 0)
        return 0;
    node = Node_FindByNameNoCase((rec->unit)->node, (g_strRAHN));   /* "RAHN" */
    if (node == 0)
        return 0;
    Part_ListFind(part, rec);
    Node_UnlinkTree(part->firstChild);
    Node_AttachKeep(NPTR(node), NPTR(part));
    Model_SetFlags2((void *)part->object, 0x100);
    Model_SetLevel((void *)part->object, (int16_t)(rec->unit)->number.u16);
    slot = Slot_FindKey(part);
    if (slot >= 0) {
        Slot_SetKey(slot, (rec->unit)->number.u32);
        Slot_SetWord48(slot, (uint32_t)Slot_FindKey(part->parent));
        Slot_LoadModel(slot, 0, part);
    }
    Sound_PlayNamedSlot((g_strAFXHDWPSB), 0, 0, 5, 0x50);     /* "AFXHDWPS" */
    if (g_netActive != 0 && (rec->unit)->number.u32 == g_playerSelf)
        Net_SendByteDword((int)(rec->unit)->number.u32, U32(data, 0x118));
    return 1;
}

// FUNCTION: HGSIM 0x1003a990
int __cdecl Slot_AllocBlocks(UnitPtr unit)
{
    uint32_t count = 0;
    SceneNode *block;
    int i, slot;

    for (i = 0; i < g_entryCount; i++)
        if (MENTRY_AT(i)->key.u32 == unit->number.u32)
            count++;
    block = Heap_AllocRaw(count * Node_Size());
    if (block == 0)
        return 0;
    for (i = 0; i < g_entryCount; i++) {
        if (MENTRY_AT(i)->key.u32 != unit->number.u32)
            continue;
        for (slot = 3; slot > -1; slot--)
            Slot_LoadModel(i, slot, (NodePtr)(void *)block);
        block++;
    }
    return 1;
}
