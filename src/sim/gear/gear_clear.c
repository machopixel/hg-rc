#include "../net/gearword_pack.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../net/net_send.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "gear_clear.h"

// FUNCTION: HGSIM 0x1004f0a6
void __cdecl Gear_ClearSlotsLast(void)
{
    int i;

    for (i = 0; i < 0x19; i++)
        g_slotsLast[i] = -1;
}
