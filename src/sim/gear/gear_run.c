#include "../ai/unit_for.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../ai/gearcalls.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "gear_run.h"
#include "../misc/gearcalls.h"

// FUNCTION: HGSIM 0x10029f50
void __cdecl Gear_RunMethods(void)
{
    int i;

    for (i = 0; i < g_unitCount; i++) {
        if (UNIT(i)->at030 != 0 && UNIT(i)->gearRec != 0) {
            Gear_Method(GearMethodRt_Of(UNIT(i)->at030), (void *)PTRTAB(i));   /* the dispatcher's argument: a unit here */
        }
    }
}
