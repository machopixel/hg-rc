#include "unit_alloc.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../util/access.h"
#include "../gear/heap_alloc.h"
#include "../data/game9.h"
#include "../crt/heap_alloc_3.h"

// FUNCTION: HGSIM 0x1002a29f
int __cdecl Unit_AllocBlock(int index)
{
    uint32_t size = (uint32_t)sizeof(Unit);  /* 0x29c, 1.2's record (1.0: 0x2a0) */
    void *block;

    if ((uint32_t)index != g_playerSelf)
        size += (uint32_t)sizeof(ControlBlock);   /* 0x5c: its control block follows the record */
    block = Heap_AllocRaw(size);
    if (block == 0)
        return 0;
    PTRTAB_SLOT(index) = (UnitPtr)block;
    return 1;
}
