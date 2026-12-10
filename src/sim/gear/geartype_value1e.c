#include "geartype_value1e.h"
#include "../data/units.h"
#include "../misc/fns_1004.h"
#include "../util/access.h"
#include "../ai/group_pick.h"
#include "../debug/debug_select.h"
#include "../misc/fns.h"
#include "../data/netgame.h"
#include "../data/gear.h"
#include "../data/game9.h"
#include "../data/sim9.h"

// FUNCTION: HGSIM 0x1004d344
int32_t __cdecl GearType_Value1e(int index)
{
    return (int32_t)g_gearTypes[index].at022;
}
