#include "node_set_3.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "node_last.h"
#include "attach_list.h"
#include "../fx/node_set.h"
#include "node_world.h"
#include "node_set.h"
#include "node_set_2.h"
#include "../util/util.h"
#include "bits_of.h"
#include "../view/view.h"
#include "cell_insert.h"
#include "../gear/heap_alloc.h"
#include "model_point.h"
#include "model_level.h"
#include "collide_nearest.h"
#include "slot_delete.h"
#include "../util/vec_normalise.h"
#include "cell_relink.h"
#include "str_compare.h"
#include "../hud/render_submit.h"
#include "../crt/hg_winheap.h"
#include "matrix_to.h"
#include "../view/camera_mode.h"
#include "node_turn.h"
#include "../data/scene.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "../crt/heap_alloc_3.h"
#include "../crt/str_compare.h"
#include "../gear/model_level.h"
#include "../gear/model_point.h"
#include "../gear/model_set_3.h"
#include "../misc/matrix_to.h"


/* The part of the set-up that Node_New and Node_InitChild share after linking the node. */
static void Node_InitFrom(NodePtr node, NodePtr parent)
{
    Mat3x4_SetIdentity((uint32_t *)NADDR(node, local));
    Quat_FromAxisAngle(0.0f, 0.0f, 0.0f, 0.0f, (float *)NADDR(node, localQuat));
    if (parent != 0) {
        Mem_Move(NADDR(node, world), NADDR(parent, world), sizeof(Mat34));
        Mem_Move(NADDR(node, worldQuat), NADDR(parent, worldQuat), sizeof(node->worldQuat));
    } else {
        Mat3x4_SetIdentity((uint32_t *)NADDR(node, world));
        Quat_FromAxisAngle(0.0f, 0.0f, 0.0f, 0.0f, (float *)NADDR(node, worldQuat));
    }
    node->at09c = 0;
    node->at0a0 = 0;
    node->object = 0;
}

// FUNCTION: HGSIM 0x100a9830
NodePtr __cdecl Node_New(NodePtr parent, uint32_t flags)
{
    NodePtr node;

    if ((flags & 2) != 0) {
        node = Heap_AllocRaw((uint32_t)sizeof(SceneNode));
        if (node == 0)
            return 0;
        node->flags = 2;
    } else if ((flags & 4) != 0) {
        node = Hg_HeapAlloc(g_heapCurrent, 1, (uint32_t)sizeof(SceneNode));
        if (node == 0)
            return 0;
        node->flags = 4;
    } else {
        return 0;
    }
    node->parent = parent;
    node->firstChild = 0;
    node->next = 0;
    if (parent != 0) {
        if ((flags & 0x10) != 0) {
            NodePtr last = Node_LastChild(parent);

            if (last != 0)
                last->next = node;
            else
                parent->firstChild = node;
        } else {
            node->next = parent->firstChild;
            parent->firstChild = node;
        }
    }
    Node_InitFrom(node, parent);
    node->flags |= 1;
    node->name = 0;
    node->at098 = g_nodeShade;
    g_nodeShade = ((g_nodeShade + 7) & 0x7f) + 0x40;
    return node;
}

// FUNCTION: HGSIM 0x100a9a1a
NodePtr __cdecl Node_InitChild(NodePtr parent, NodePtr node)
{
    node->parent = parent;
    node->firstChild = 0;
    if (parent != 0) {
        node->next = parent->firstChild;
        parent->firstChild = node;
    } else {
        node->next = 0;
    }
    Node_InitFrom(node, parent);
    node->flags = 1;
    node->name = 0;
    node->at098 = g_nodeShade;
    g_nodeShade = ((g_nodeShade + 7) & 0x7f) + 0x40;
    return node;
}

// FUNCTION: HGSIM 0x100a9e1a
void __cdecl Node_SetMatrix(NodePtr node, const void *src)
{
    int i;

    for (i = 0; i < 9; i++)
        node->local.m[i].u32 = ((const uint32_t *)src)[i];   /* the local matrix's first 9 dwords */
    Matrix_ToQuat((float *)(src), (float *)(NADDR(node, localQuat)));
    node->flags |= 1;
    node->flags |= 0x4000;
}

// FUNCTION: HGSIM 0x100aa8cb
void __cdecl Node_Detach(NodePtr node)
{
    NodePtr self = node;
    NodePtr parent = node->parent;

    if (parent != 0) {
        if (parent->firstChild == self) {
            parent->firstChild = node->next;
        } else {
            NodePtr p;

            for (p = parent->firstChild; p != 0; p = p->next) {
                if (p->next == self) {
                    p->next = node->next;
                    break;
                }
            }
        }
    }
    node->parent = 0;
    node->next = 0;
    Mem_Move(NADDR(node, local), NADDR(node, world), sizeof(Mat34));
    Mem_Move(NADDR(node, localQuat), NADDR(node, worldQuat), sizeof(node->localQuat));
    node->flags |= 0x4000;
    node->flags &= ~0x8000u;
    node->flags |= 1;
    if (node->object != 0) {
        node->object->level = 0xffff;
        Cell_Unlink(node->object);
        Cell_RelinkMoved(node->object);
    }
    Node_Update(node);
}

// FUNCTION: HGSIM 0x100aae7b
void __cdecl Node_SetLevel(NodePtr node, int level, uint32_t key)
{
    int current = (int)((Model_LevelOf(node->object) & 0xf0) >> 4);
    NodePtr child;

    if (level <= 0 || level >= 0x10 || level <= current)
        return;
    level <<= 4;
    if (node->object != 0 && node->object->key == key)
        Model_SetLevelWord(&node->object->flags.u16, (uint32_t)level);
    for (child = node->firstChild; child != 0; child = child->next)
        Node_SetLevel(child, level >> 4, key);
}

// FUNCTION: HGSIM 0x100aaf32
void __cdecl Node_Free(NodePtr node)
{
    if (node == 0 || node->object == 0)
        return;
    Model_SetFlags2(node->object, 0x50);
    Node_Detach(node);
    Node_UnlinkTree(node);
    Node_UnlinkCellsTree(node);
    Node_Update(node);
    Slot_DeleteObjects(node);
}

// FUNCTION: HGSIM 0x100ab186
void __cdecl Node_AttachKeep(NodePtr a, NodePtr b)
{
    uint32_t x, y, z;

    if (a == 0 || b == 0)
        return;
    Node_Reparent(b, a);
    Node_SetLocalPosition(b, 0, 0, 0);
    Node_LocalPoint(a, (float *)&x, (float *)&y, (float *)&z);
    Node_SetRotation(b, x, y, z, 0);
}
