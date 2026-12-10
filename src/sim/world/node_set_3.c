#include "../fx/node_set.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "node_next.h"
#include "../files/draw_alloc.h"
#include "hg_heap.h"
#include "str_compare.h"
#include "hudobj_hide.h"
#include "cell_relink.h"
#include "../ai/tar_entry.h"
#include "../crt/hg_winheap.h"
#include "../crt/crt_ch.h"
#include "matrix_to.h"
#include "node_set_3.h"
#include "../crt/crt_c.h"
#include "../data/scene.h"
#include "../data/game9.h"
#include "../crt/str_compare.h"
#include "../misc/matrix_to.h"

// FUNCTION: HGSIM 0x100a9c25
void __cdecl Node_RebuildLocal(NodePtr obj)
{
    uint32_t a, b, c;

    if ((obj->flags & 0x4000) != 0)
        return;
    a = obj->local.m[9].u32;
    b = obj->local.m[10].u32;
    c = obj->local.m[11].u32;
    Quat_ToMatrix((const float *)(NADDR(obj, localQuat)), (float *)(NADDR(obj, local)));
    obj->local.m[9].u32 = a;
    obj->local.m[10].u32 = b;
    obj->local.m[11].u32 = c;
    obj->flags = obj->flags | 0x4000;
}

// FUNCTION: HGSIM 0x100a9dc3
void __cdecl Node_SetWorld(NodePtr obj, const void *src)
{
    Mem_Move(NADDR(obj, local), src, sizeof(Mat34));
    Matrix_ToQuat((float *)(src), (float *)(NADDR(obj, localQuat)));
    obj->flags = obj->flags | 1;
    obj->flags = obj->flags | 0x4000;
}

// FUNCTION: HGSIM 0x100aa39f
void __cdecl Node_RelinkMovedTree(NodePtr node)
{
    NodePtr child;

    if (node->object != 0 && (node->object->flags2 & 0xf0) != 0x70)
        Cell_RelinkMoved(node->object);
    for (child = node->firstChild; child != 0; child = child->next)
        Node_RelinkMovedTree(NPTR(child));
}

// FUNCTION: HGSIM 0x100aa592
void __cdecl Node_SetStateTree(NodePtr node, int32_t state)
{
    NodePtr child;

    if (node->object != 0)
        Obj_SetCellState(node->object, state);
    for (child = node->firstChild; child != 0; child = child->next)
        Node_SetStateTree(NPTR(child), state);
}

// FUNCTION: HGSIM 0x100aab03
void __cdecl Node_DetachTree(NodePtr node, void(__cdecl *callback)(void *))
{
    NodePtr child, next;

    Node_Detach(node);
    for (child = node->firstChild; child != 0; child = next) {
        next = child->next;
        Node_DetachTree(child, callback);
    }
    if (node->object != 0 && callback != 0)
        callback(node->object);
    if ((node->flags & 4) != 0)
        Hg_HeapFree(g_heapCurrent, 1, node);
}

// FUNCTION: HGSIM 0x100aab8e
NodePtr __cdecl Node_FindByName(NodePtr node, const char *name)
{
    NodePtr child;

    if (node->name == 0 || Str_CompareNoCase((const char *)BYTES(node->name), name) != 0) {
        for (child = node->firstChild; child != 0; child = child->next) {
            NodePtr found = Node_FindByName(NPTR(child), name);

            if (found != 0)
                return found;
        }
        return 0;
    }
    return node;
}
