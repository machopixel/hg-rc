#include "../files/res_collect.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "../files/node_set.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "hudobj_set_4.h"

// FUNCTION: HGSIM 0x10028a26
void __cdecl HudObj_SetWordF4(HudPtr obj, void *value)
{
    obj->pair = value;
}
