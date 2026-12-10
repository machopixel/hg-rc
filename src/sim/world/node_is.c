#include "../render/list_move.h"
#include "../data/modelobject.h"
#include "../util/access.h"
#include "node_is.h"

// FUNCTION: HGSIM 0x100d2c4f
int __cdecl Node_IsUnlinked(const struct ModelObject *obj)
{
    return (obj->flags.u16 & 0x1000) != 0;
}
