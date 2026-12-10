#include "../fx/shot_unwatch.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "../data/debris.h"
#include "hudobj_method108.h"

// FUNCTION: HGSIM 0x1002895a
void __cdecl HudObj_Method108Default(const void *a)
{
    (void)a;
}

// FUNCTION: HGSIM 0x10028a74
void __cdecl HudObj_SetWord6(HudPtr obj, int16_t value)
{
    obj->word6.u16 = (uint16_t)value;
}
