#include "../hud/hudobj_set_3.h"
#include "../data/modelobject.h"
#include "../data/hudobject.h"
#include "collide_segment.h"
#include "../util/access.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../misc/misc_kinds.h"
#include "world_chunk_2.h"

// FUNCTION: HGSIM 0x1002dc46
int __cdecl Obj_HasContactPoint(MdlPtr obj)
{
    return W7l_HasContactPoint(obj->at034.u32);     /* by kind (misc/misc_kinds.c; the original's table +8) */
}
