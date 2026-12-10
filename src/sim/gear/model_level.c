#include "../world/model_level.h"
#include "../data/modelobject.h"
#include "../data/mesh.h"
#include "../util/access.h"
#include "../data/texts.h"
#include "model_level.h"

// FUNCTION: HGSIM 0x10008e8b
void __cdecl Model_SetBlockWord(MdlPtr obj, uint32_t value)
{
    MeshBlock *target = obj->block;

    if (target != 0)
        target->range.u32 = value;
}

// FUNCTION: HGSIM 0x100093ea
uint32_t __cdecl Model_LevelOf(MdlPtr obj)
{
    if (obj == NULL)
        return 0;
    return obj->flags.u16 & 0x7ef0;
}
