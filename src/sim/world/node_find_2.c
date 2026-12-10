#include "../gear/node_find.h"
#include "../data/nodecopy.h"
#include "../data/scenenode.h"
#include "../data/modelentry.h"
#include "../data/units.h"
#include "obj_ensure.h"
#include "../misc/fns.h"
#include "palette_shift.h"
#include "node_last.h"
#include "node_set.h"
#include "node_set_2.h"
#include "node_set_3.h"
#include "str_compare.h"
#include "../files/crt_str.h"
#include "../util/access.h"
#include "../data/gearblock.h"
#include "../util/util.h"
#include "slot_delete.h"
#include "../data/world.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "../fx/fade_restart.h"
#include "node_find_2.h"
#include "slot_claim.h"
static const char g_treeNamePof[4] = "POF";  /* "POF" (was 0x1014c9a8) */
static const char g_treeNameWbz[4] = "WBZ";  /* "WBZ" (was 0x1014c9a4) */
static const char g_treeNameWrf[4] = "WRF";  /* "WRF" (was 0x1014c9a0) */

#define W9C_NAME(obj) ((const char *)Node_NamePtr(NPTR((obj))))

// FUNCTION: HGSIM 0x1009d90e
NodePtr __cdecl Node_FindKey(const NodeCopy *node, int32_t keep, int32_t index)
{
    uint32_t created = 0;
    NodePtr obj;
    GearPtr owner = 0;

    if (node == 0)
        return 0;
    obj = node->node;
    if (obj == 0)
        return 0;
    if (keep == 0 && Crt_StrStr(W9C_NAME(obj), g_treeNameWrf) == 0
        && Crt_StrStr(W9C_NAME(obj), g_treeNameWbz) == 0) {
        Fade_Restart(obj, ObjectDoneRt_Of(RT_Slot_DeleteObjects));
        Slot_ClearKey(obj);
    } else {
        NodePtr fresh;
        ModelEntry *slot;
        int k;

        if (index >= 0 && index < 0x19)
            owner = UNIT(index)->gearRec;
        fresh = Node_New(NPTR(node->parent), 10);
        if (fresh == 0)
            return 0;
        Node_SetName(NPTR(fresh), obj->name);
        slot = MENTRY_AT(g_entryCount);
        g_entryCount = (int32_t)(u32a)((u32a)g_entryCount + (1));
        Mem_Move(slot, MENTRY_AT(Slot_FindKey(obj)), sizeof(ModelEntry));
        slot->modelKey = fresh;
        slot->key.u32 = (uint32_t)index;
        slot->level.u32 = 0xffffffffu;
        slot->word48.u32 = (uint32_t)Slot_FindKey(node->parent);
        for (k = 0; k < 4; k++)
            slot->objects[k] = 0;
        if (Crt_StrStr(W9C_NAME(obj), g_treeNamePof) != 0)
            owner->mountNodes[owner->at5fb.u32] = NPTR(fresh);
        if (node->child != 0)
            node->child->parent = fresh;
        obj = fresh;
        created = 1;
    }
    Node_SetLocalPosition(NPTR(obj), node->pos[0], node->pos[1], node->pos[2]);
    Node_SetRotation(NPTR(obj), node->turn[0], node->turn[1], node->turn[2], 0);
    obj->firstChild = NPTR(Node_FindKey(node->child, (int32_t)created, index));
    obj->next = NPTR(Node_FindKey(node->next, keep, index));
    obj->parent = NPTR(node->parent);
    return obj;
}
