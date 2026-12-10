#include "hudobj_set_3.h"
#include "../data/hudobject.h"
#include "../world/collide_segment.h"
#include "../util/access.h"
#include "../data/strings9.h"
#include "../data/tables9.h"

// FUNCTION: HGSIM 0x10028965
void __cdecl HudObj_SetWord8(HudPtr obj, uint32_t value)
{
    obj->at008.u32 = value;
}

// FUNCTION: HGSIM 0x10028a15
void __cdecl HudObj_SetSelection(HudPtr obj, void *value)
{
    obj->anchor = (ScreenPoint *)value;
}
