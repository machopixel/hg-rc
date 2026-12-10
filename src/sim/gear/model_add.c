#include "../debug/model_add.h"
#include "../data/modelobject.h"
#include "../util/access.h"
#include "../data/mesh.h"
#include "../files/res_collect.h"
#include "../data/debug.h"
#include "../data/tables9.h"
#include "model_add.h"

// FUNCTION: HGSIM 0x100091f7
ModelPoly *__cdecl Model_AddFace(MdlPtr obj, unsigned short value)
{
    MeshBlock *block = obj->block;
    ModelPoly *entry;

    if (block == 0)
        return 0;
    entry = MESH_POLYS(block) + block->polyCount.s16;
    entry->owner = obj;
    entry->kind = value;
    entry->count = 0;
    entry->flags = 0;
    block->polyCount.u16 = (uint16_t)(block->polyCount.u16 + 1);
    return entry;
}
