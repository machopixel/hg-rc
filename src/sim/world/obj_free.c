#include "../sound/obj_free.h"
#include "../data/mesh.h"
#include "../data/modelobject.h"
#include "../util/access.h"
#include "../crt/heap_alloc.h"
#include "cell_insert.h"
#include "node_set_2.h"
#include "../crt/hg_winheap.h"
#include "../sound/mono_show.h"
#include "../ai/ai_pick.h"
#include "../weapon/obj_box.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "../misc/sight_can.h"
#include "obj_box.h"
#include "obj_free.h"

typedef void(__cdecl *Fn1002feef)(void *obj);
typedef int(__cdecl *Fn1000a6f0)(uint32_t a, uint32_t b);
typedef uint32_t(__cdecl *Fn1000ea40)(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint16_t a5, uint32_t a6);


// FUNCTION: HGSIM 0x10009369
void __cdecl Obj_FreeBlocks(MdlPtr obj)
{
    MeshBlock *block = obj->firstBlock;

    while (block != 0) {
        MeshBlock *cur = block;

        block = cur->next;
        Heap_Free(cur->points);
        Heap_Free(cur->polys);
        Heap_Free(cur);
    }
    Obj_FreeBox(obj);
    Hg_HeapFree(g_heapCurrent, 1, obj);
}

// FUNCTION: HGSIM 0x1000c5f8
int __cdecl Sight_Blocked(UnitPtr a)
{
    return Sight_CanSeeTarget(a, 0) == 0;
}
