#include "model_new.h"
#include "../data/modelobject.h"
#include "../util/access.h"
#include "../data/mesh.h"
#include "../util/util.h"
#include "../world/str_compare.h"
#include "../crt/hg_winheap.h"
#include "../data/debug.h"
#include "../data/game9.h"
#include "../crt/str_compare.h"
#include "model_set_3.h"

static float key_float(uint32_t bits)
{
    union {
        uint32_t u;
        float f;
    } v;

    v.u = bits;
    return v.f;
}

// FUNCTION: HGSIM 0x10008cbc
MeshBlock *__cdecl Model_NewBlock(MdlPtr owner, uint32_t key, int n, int m)
{
    uint32_t pointBytes, polyBytes;
    MeshBlock *block;
    MeshBlock *cur;

    if (owner == 0)
        return 0;
    if (m == 0)
        m = 1;
    pointBytes = (uint32_t)n * (uint32_t)sizeof(SceneVertex);
    polyBytes = (uint32_t)m * (uint32_t)sizeof(ModelPoly);
    block = Hg_HeapAlloc(g_heapCurrent, 1, (uint32_t)sizeof(MeshBlock));
    if (block == 0)
        return 0;
    Mem_Fill(block, 0, (uint32_t)sizeof(MeshBlock));
    block->points = Hg_HeapAlloc(g_heapCurrent, 1, pointBytes);
    block->polys = Hg_HeapAlloc(g_heapCurrent, 1, polyBytes);
    if (block->points == 0 || block->polys == 0) {
        Hg_HeapFree(g_heapCurrent, 1, block->points);
        Hg_HeapFree(g_heapCurrent, 1, block->polys);
        Hg_HeapFree(g_heapCurrent, 1, block);
        return 0;
    }
    Mem_Fill(block->points, 0, pointBytes);
    Mem_Fill(block->polys, 0, polyBytes);
    block->range.u32 = key;
    block->vertexCount.u16 = 0;
    block->polyCount.u16 = 0;
    block->stamp = 0;
    block->word14 = 0;
    Model_SetBlock(owner, block);
    if (owner->firstBlock == 0) {
        owner->firstBlock = block;
        block->next = 0;
        return block;
    }
    cur = (owner->firstBlock);
    if (key_float(cur->range.u32) > key_float(key)) {
        block->next = cur;
        owner->firstBlock = block;
        return block;
    }
    while (cur->next != 0) {
        if (key_float(cur->next->range.u32) > key_float(key))
            break;
        cur = cur->next;
    }
    block->next = cur->next;
    cur->next = block;
    return block;
}

// FUNCTION: HGSIM 0x10008f1c
MdlPtr __cdecl Model_NewBlockRecord(int a, int b)
{
    MdlPtr rec = Hg_HeapAlloc(g_heapCurrent, 1, (uint32_t)sizeof(ModelObject));

    if (rec == 0)
        return 0;
    rec->flags.u16 = (uint16_t)(g_newRecordTag | 0x8000u);
    rec->owner = 0;
    rec->firstBlock = 0;
    rec->block = 0;
    if (Model_NewBlock(rec, 0, a, b) == 0) {
        Hg_HeapFree(g_heapCurrent, 1, rec);
        return 0;
    }
    rec->flags2 = 0;
    rec->key = 0;
    rec->level = 0;
    rec->bounds[0].world[2].u32 = 0;
    rec->bounds[0].world[1].u32 = 0;
    rec->bounds[0].world[0].u32 = 0;
    rec->bounds[0].local[2].u32 = 0;
    rec->bounds[0].local[1].u32 = 0;
    rec->bounds[0].local[0].u32 = 0;
    rec->bounds[1].world[2].u32 = 0;
    rec->bounds[1].world[1].u32 = 0;
    rec->bounds[1].world[0].u32 = 0;
    rec->bounds[1].local[2].u32 = 0;
    rec->bounds[1].local[1].u32 = 0;
    rec->bounds[1].local[0].u32 = 0;
    rec->bounds[2].world[2].u32 = 0;
    rec->bounds[2].world[1].u32 = 0;
    rec->bounds[2].world[0].u32 = 0;
    rec->bounds[2].local[2].u32 = 0;
    rec->bounds[2].local[1].u32 = 0;
    rec->bounds[2].local[0].u32 = 0;
    rec->bounds[0].radius.u32 = 0;
    rec->bounds[1].radius.u32 = 0;
    rec->bounds[2].radius.u32 = 0;
    rec->box = 0;
    rec->cellNext = 0;
    rec->cellPrev = 0;
    rec->chainNext = 0;
    rec->chainPrev = 0;
    rec->listPrev = 0;
    rec->listNext = 0;
    rec->list2Next = 0;
    rec->list2Prev = 0;
    rec->at094.u32 = 0;
    rec->at034.u32 = 4;
    rec->at09c.u32 = 0;
    rec->at0b0.u32 = 0;
    return rec;
}
