#include "../util/util.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../util/access.h"
#include "../data/readout.h"
#include "model_set_3.h"

// FUNCTION: HGSIM 0x10008c69
void __cdecl Model_SetBlock(MdlPtr obj, struct MeshBlock *value)
{
    obj->block = value;
}

// FUNCTION: HGSIM 0x10009408
void __cdecl Model_SetFlags2(MdlPtr obj, unsigned short v)
{
    if (obj != 0)
        obj->flags2 = v;
}

// FUNCTION: HGSIM 0x100096ee
NodePtr __cdecl Model_Owner(MdlPtr obj)
{
    return obj->owner;
}

// FUNCTION: HGSIM 0x100096f9
void __cdecl Model_SetOwner(MdlPtr obj, NodePtr value)
{
    obj->owner = value;
}
