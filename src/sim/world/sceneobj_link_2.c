#include "../hud/cache_load.h"
#include "../data/sceneobject.h"
#include "../data/scenenode.h"
#include "../data/targetrecord.h"
#include "../ai/ai_find.h"
#include "../hud/ai_choose.h"
#include "../util/access.h"
#include "obj_height.h"
#include "node_delete.h"
#include "../gear/obj_tree.h"
#include "cache_release.h"
#include "sceneobj_load.h"
#include "../data/scene.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "obj_tree_2.h"
#include "sceneobj_activate.h"
#include "sceneobj_delete.h"
#include "sceneobj_link_2.h"

/* Entry i of the table 0x101a2100 (0x88 bytes), and the record k of the table 0x109e9ba0 (0x50 bytes). */
#define ENTRY(i) (SOBJ_AT((i)))
#define RECORD(k) (TGT_AT(k))

// FUNCTION: HGSIM 0x100b45b4
void __cdecl SceneObj_LinkRecords(TargetRecord *obj)
{
    int32_t index = -1;

    (ENTRY(obj->object.u32))->flags |= 0x200;
    if (obj->object.s32 != -1)
        index = SceneObj_Link(obj->object.s32);
    if (index != -1 && ((ENTRY(index))->flags & 0x400) != 0) {
        TargetRecord *rec = RECORD((ENTRY(index))->recordIndex.u32);

        if ((rec->flags.s16 & 0x400) != 0 && (rec->flags.s16 & 0x8000) != 0) {
            Obj_ReleaseTree((ENTRY(index))->node, ObjectDoneRt_Of(RT_Node_DeleteTree), 0);
            SceneObj_Activate((uint32_t)index);
        }
    }
    SceneObj_PropagateHidden();
}

// FUNCTION: HGSIM 0x100b469d
void __cdecl SceneObj_PropagateHidden(void)
{
    int32_t i;

    for (i = 0; i < ((int32_t)g_sceneObjs.fieldCount); i++) {
        SObjPtr e = ENTRY(i);

        if (e->parentIndex.s32 > -1) {
            if (((ENTRY(e->parentIndex.s32))->flags & 0x200) != 0 && (e->flags & 0x200) == 0) {
                g_sceneObjs.loadPending = 1;
                SceneObj_Link(i);
            }
            if (((ENTRY(e->parentIndex.s32))->flags & 0x800) != 0) {
                if ((e->flags & 0x800) == 0) {
                    g_sceneObjs.loadPending = 1;
                    e->flags |= 0x800;
                    SceneObj_DeleteObject(i);
                }
            } else if ((e->flags & 0x800) != 0 && (e->flags & 0x200) == 0) {
                g_sceneObjs.loadPending = 1;
                e->flags &= ~0x800u;
                if (SceneObj_LoadModel(i, e->value) != 0) {
                    int32_t k = (ENTRY(i))->recordIndex.s32;

                    if (k != -1 && ((RECORD(k))->flags.s16 & 0x8000) != 0) {
                        Obj_ReleaseTree((ENTRY(i))->node, ObjectDoneRt_Of(RT_Node_DeleteTree),
                                     0);
                        SceneObj_Activate((uint32_t)i);
                    }
                } else {
                    e->flags &= 0x800;      /* keeps only the bit just cleared: 0 (as in the original) */
                }
            }
        }
        if (g_sceneObjs.entryFlag != 0 && e->node != 0 && (e->node)->parent == 0)
            Obj_UpdateBounds(e->object);
    }
}
