#include "../world/debris_find.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "../data/debris.h"
#include "../data/radio.h"
#include "../data/records9.h"
#include "hudobj_set_5.h"

// FUNCTION: HGSIM 0x10028973
void __cdecl HudObj_SetWordC(HudPtr p, uint32_t value)
{
    p->view.u32 = value;
}
