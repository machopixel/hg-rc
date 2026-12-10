#include "gearstat_sqrt.h"
#include "../misc/fns_1004.h"
#include "gearword_low.h"
#include "../util/access.h"
#include "../data/gear.h"
#include "gearword_field0.h"

// FUNCTION: HGSIM 0x1004c362
int __cdecl GearStat_SqrtPlusOption(uint32_t word)
{
    int root = (int)SIM_CALL_100fca04((double)(int32_t)GearWord_Low(word));

    return (int)((uint32_t)root + g_gearOptionTable.rows[GearWord_High((int)word)].at028);
}
