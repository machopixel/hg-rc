#include "../misc/audio_set.h"
#include "../data/units.h"
#include "gearcalls.h"
#include "../util/access.h"
#include "../gear/gearstat_ratio.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "unit_for_2.h"
#include "../misc/gearcalls.h"

// FUNCTION: HGSIM 0x10029fba
void __cdecl Unit_ForEachCallback34(void)
{
    int i;

    for (i = 0; i < g_unitCount; i++) {
        uint32_t fn = UNIT(i)->at034;
        GearPtr arg = UNIT(i)->gearRec;

        if (fn != 0 && arg != 0)
            Gear_Method(GearMethodRt_Of(fn), (void *)arg);   /* the dispatcher's argument: a gear block here */
    }
}
