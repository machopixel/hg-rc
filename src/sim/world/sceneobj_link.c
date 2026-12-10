#include "cache_release.h"
#include "../data/sceneobject.h"
#include "../data/targetrecord.h"
#include "../files/array_binary.h"
#include "sceneobj_list.h"
#include "model_get.h"
#include "../render/light_set_2.h"
#include "node_world.h"
#include "node_set.h"
#include "node_set_2.h"
#include "node_turn.h"
#include "str_compare.h"
#include "../util/access.h"
#include "sceneobj_load.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../crt/str_compare.h"
#include "node_matrix.h"
#include "../data/matrix.h"
#include "sceneobj_run.h"

#define LINK(i) (SOBJ_AT((i)))

// FUNCTION: HGSIM 0x100b43ce
int __cdecl SceneObj_Link(int index)
{
    SObjPtr rec = LINK(index);
    TargetRecord *target; MdlPtr obj; NodePtr node = 0;
    uint8_t matrix[0x30], other[0x30];
    uint32_t px = 0, py = 0, pz = 0;
    int next;

    if (rec->recordIndex.s32 == -1)
        return -1;
    target = TGT_AT(rec->recordIndex.s32);
    rec->flags |= 0x200;
    rec->flags |= 0x800;
    target->flags.u16 |= 4;
    target->object.u32 = 0xffffffffu;
    SceneObj_ListClear(index);
    obj = rec->object;
    if (obj != 0) {
        node = rec->node;
        if (node != 0) {
            Mem_Move(matrix, Node_WorldMatrix(node), sizeof(Mat34));
            Mem_Move(other, Node_Matrix(node), sizeof(Mat34));
            Node_LocalPoint(node, (float *)&px, (float *)&py, (float *)&pz);
        }
        Obj_Delete(obj);
        rec->object = 0;
        rec->node = 0;
    }
    next = (int32_t)rec->at020;
    if (next == -1)
        return next;
    rec = LINK(next);
    rec->flags &= ~0x800u;
    if (SceneObj_LoadModel(next, rec->value) == 0) {
        rec->flags &= 0x800u;
        return -1;
    }
    node = rec->node;
    if (node != 0) {
        Node_SetWorldQuat(node, matrix);
        Node_SetLocal(node, matrix);
        Node_SetRotation(node, px, py, pz, 0);
    }
    SceneObj_RunTimers(next);
    if (node != 0)
        Node_UpdateWorld(node);
    return next;
}
