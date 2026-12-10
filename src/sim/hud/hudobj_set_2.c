#include "hudobj_set.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "../data/records9.h"


// FUNCTION: HGSIM 0x10028a07
void __cdecl HudObj_SetWord30(HudPtr p, uint32_t v)
{
    p->mode.u32 = v;
}
