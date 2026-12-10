#include "../render/render_defs.h"
#include "../data/mesh.h"
#include "../data/modelobject.h"
#include "../data/unitparts.h"
#include "../world/model_get.h"
#include "../util/access.h"
#include "../data/weapons.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "model_get_2.h"

// FUNCTION: HGSIM 0x100096b2
void __cdecl Model_SetFaceWord(MdlPtr obj, int index, unsigned value)
{
    MeshBlock *p = obj->block;

    if (p != 0 && index < (int32_t)p->polyCount.s16)
        MESH_POLYS(p)[index].kind = (uint16_t)value;
}
