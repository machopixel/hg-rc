#include "../world/hudobj_hide.h"
#include "../data/hudobject.h"
#include "../world/fns.h"
#include "../world/camera_load.h"
#include "../util/access.h"
#include "hudobj_hide.h"

// FUNCTION: HGSIM 0x10028a92
void __cdecl HudObj_Hide(HudPtr obj)
{
    obj->shown.u16 = 0;
}
