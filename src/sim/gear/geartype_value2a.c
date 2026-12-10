#include "../misc/fns_1004.h"
#include "../data/groups.h"
#include "../data/gear.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "geartype_value2a.h"

// FUNCTION: HGSIM 0x1004d330
int __cdecl GearType_Value2a(int index)
{
    return (int)g_gearTypes[index].at02e;
}
