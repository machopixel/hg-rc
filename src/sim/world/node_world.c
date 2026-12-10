#include "node_world.h"
#include "../data/matrix.h"
#include "../data/scenenode.h"
#include "attach_free.h"
#include "../util/access.h"
#include "cell_insert.h"
#include "fns.h"
#include "../crt/crt_f_2.h"
#include "../crt/crt_f.h"
#include "../crt/heap_alloc.h"
#include "matrix_to.h"
#include "../render/render_clip_3.h"
#include "../util/hudobj_init.h"
#include "world_interp.h"
#include "../util/math_build.h"
#include "node_find.h"
#include "node_set_3.h"
#include "keyboard_flush.h"
#include "../debug/debug_print.h"
#include "../data/drawsort.h"
#include "../data/scene.h"
#include "../data/records10.h"
#include "../debug/error_system.h"
#include "../misc/matrix_to.h"


// FUNCTION: HGSIM 0x100a8816
int __cdecl Poly_AllocBuffers(int arenaKiB, int sortEntries)
{
    uint32_t size;

    g_sortCapacity = (uint32_t)sortEntries;
    g_sortArenaBytes = (uint32_t)arenaKiB << 10;
    size = ((uint32_t)arenaKiB << 10) + (g_sortCapacity << 1) * (uint32_t)sizeof(SortEntry);
    g_polySort.buffer = (uint8_t *)Heap_AllocZero(size);
    if (g_polySort.buffer == 0)
        Error_System(0x18, (const char *)(0));
    Mem_FillRet((void *)(g_polySort.buffer), 0, size);
    g_sortBase = g_polySort.buffer;
    g_sortListStart = (SortEntry *)(g_polySort.buffer + g_sortArenaBytes);     /* the list follows the arena */
    g_polySort.listEnd = g_sortListStart + g_sortCapacity;
    g_sortNext = g_sortBase;
    g_sortTop = g_sortBase + g_sortArenaBytes - 0x30u;
    Trig_InitTables();
    return Math_BuildFovTables();     /* the original returns what 0x10084a17 leaves in eax */
}

// FUNCTION: HGSIM 0x100a9ca3
void __cdecl Node_WorldPoint(NodePtr obj, float *a, float *b, float *c)
{
    Node_RebuildWorldOnce(obj);
    Mat3_ToAngles(&obj->world.m[0].f32, a, b, c);   /* the world matrix (+0x4c) */
}

// FUNCTION: HGSIM 0x100aa351
void __cdecl Node_UnlinkTree(NodePtr node)
{
    NodePtr child;

    if (node->object != 0)
        Cell_Unlink(node->object);
    for (child = node->firstChild; child != 0; child = child->next)
        Node_UnlinkTree(NPTR(child));
}

// FUNCTION: HGSIM 0x100aa454
void __cdecl Node_RelinkCellsTree(NodePtr node)
{
    NodePtr child;

    if (node->object != 0)
        Cell_RelinkFlagged(node->object);
    for (child = node->firstChild; child != 0; child = child->next)
        Node_RelinkCellsTree(NPTR(child));
}

// FUNCTION: HGSIM 0x100aa812
void __cdecl Node_SetLocal(NodePtr dst, const void *src)
{
    Matrix_ToQuat((float *)(src), &dst->localQuat[0].f32);   /* the local quaternion (+0x3c) */
    dst->flags = dst->flags & 0xffffbfffu;
    dst->local.m[9].u32 = ((const Mat34 *)src)->m[9].u32;
    dst->local.m[10].u32 = ((const Mat34 *)src)->m[10].u32;
    dst->local.m[11].u32 = ((const Mat34 *)src)->m[11].u32;
}

// FUNCTION: HGSIM 0x100aa863
void *__cdecl Node_WorldMatrix(NodePtr obj)
{
    Node_RebuildWorldOnce(obj);
    return &obj->world;
}

// FUNCTION: HGSIM 0x100aaf9b
void __cdecl Node_FreeTree(NodePtr node)
{
    if (node == 0)
        return;
    if (node->next != 0)
        Node_FreeTree(node->next);
    if (node->firstChild != 0)
        Node_FreeTree(node->firstChild);
    Node_Free(node);
}

// FUNCTION: HGSIM 0x100ac58e
void __cdecl Attach_Unlink(int index)
{
    if (index < 0 || index >= ((int32_t)g_listCount))
        return;
    Node_UnlinkTree(g_listItems[index].node);
    Attach_Free(index);
}
