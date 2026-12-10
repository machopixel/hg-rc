#include "../render/model_get.h"
#include "../data/mesh.h"
#include "../data/modelobject.h"
#include "../util/access.h"
#include "../data/debug.h"
#include "model_get.h"

// FUNCTION: HGSIM 0x100094df
void __cdecl Model_GetBlockOffsets(MdlPtr obj, int32_t *a, int32_t *b)
{
    MeshBlock *link = obj->block;

    if (link == 0)
        return;
    if (a != 0)
        *a = link->vertexCount.s16;
    if (b != 0)
        *b = link->polyCount.s16;
}
