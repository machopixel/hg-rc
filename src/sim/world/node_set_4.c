#include "node_set.h"
#include "../data/matrix.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "cell_insert.h"
#include "../util/access.h"
#include "../crt/crt_ch.h"
#include "node_clear.h"
#include "matrix_to.h"
#include "../hud/cell_for.h"
#include "node_find.h"
#include "../crt/crt_str_2.h"
#include "../data/world.h"
#include "../data/records9.h"
#include "../misc/matrix_to.h"
#include "cell_for.h"

// FUNCTION: HGSIM 0x100a9b8d
void __cdecl Node_SetName(NodePtr obj, const char *text)
{
    obj->name = Crt_StrDup(text);
}

// FUNCTION: HGSIM 0x100aa4a2
void __cdecl Node_LinkCellsTree(NodePtr obj)
{
    NodePtr child;

    if (obj->object != 0)
        Cell_MoveToLast(obj->object);
    for (child = obj->firstChild; child != 0; child = child->next)
        Node_LinkCellsTree(NPTR(child));
}

// FUNCTION: HGSIM 0x100aa4f0
void __cdecl Node_SetFlagsTree(NodePtr obj, int value)
{
    NodePtr child;

    if (obj->object != 0)
        obj->object->flags2 = (uint16_t)value;
    for (child = obj->firstChild; child != 0; child = child->next)
        Node_SetFlagsTree(NPTR(child), value);
}

// FUNCTION: HGSIM 0x100aa799
void __cdecl Node_Update(NodePtr obj)
{
    Node_UpdateTree(obj);
    if (g_world.gridOn != 0 && obj->parent == 0)
        Cell_ForSceneObject(obj->object);
}

// FUNCTION: HGSIM 0x100aa87a
void __cdecl Node_SetWorldQuat(NodePtr obj, const void *src)
{
    Matrix_ToQuat((float *)(src), (float *)(NADDR(obj, worldQuat)));
    obj->flags &= ~0x8000u;
    obj->world.m[9].u32 = ((const Mat34 *)src)->m[9].u32;
    obj->world.m[10].u32 = ((const Mat34 *)src)->m[10].u32;
    obj->world.m[11].u32 = ((const Mat34 *)src)->m[11].u32;
}

// FUNCTION: HGSIM 0x100ab151
void __cdecl Node_PublishLevel(NodePtr a, uint32_t b, NodePtr *p3, NodePtr *p4)
{
    if (a == 0)
        return;
    Node_FindLevelReverse(a->firstChild, b);
    *p4 = g_levelNodes.published;
    *p3 = g_levelNodes.object;
}
