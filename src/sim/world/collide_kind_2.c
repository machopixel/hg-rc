#include "hudobj_hide.h"
#include "../data/modelobject.h"
#include "../data/hudobject.h"
#include "fns.h"
#include "camera_load.h"
#include "../util/access.h"

// FUNCTION: HGSIM 0x1002d244
int __cdecl Collide_KindPointNone(const void *a, uint32_t b, uint32_t c, uint32_t d)
{
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    return 0;
}

// FUNCTION: HGSIM 0x1002d890
void __cdecl Obj_SetCellState(MdlPtr obj, int32_t state)
{
    obj->at034.s32 = state;
    if (state == 4)
        Cell_Hide(obj);
    else
        Cell_RelinkFlagged(obj);
}
