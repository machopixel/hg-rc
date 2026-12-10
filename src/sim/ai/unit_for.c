#include "unit_for.h"
#include "../data/units.h"
#include "../util/access.h"
#include "gearcalls.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../misc/gearcalls.h"

// FUNCTION: HGSIM 0x1002a019
void __cdecl Unit_ForEachCallback38(void)
{
    int i;

    for (i = 0; i < g_unitCount; i++) {
        if (UNIT(i)->at038 != 0 && UNIT(i)->gearRec != 0) {
            Gear_Method(GearMethodRt_Of(UNIT(i)->at038), (void *)UNIT(i)->gearRec);   /* the dispatcher's argument: a gear block here */
        }
    }
}

// FUNCTION: HGSIM 0x1002a086
void __cdecl Unit_CurrentCallback3c(void)
{
    UnitPtr rec = PTRTAB(((s32a)g_playerSelf));

    if (rec != 0) {
        uint32_t method = rec->at03c;

        if (method != 0 && rec->gearRec != 0)
            Gear_Method(GearMethodRt_Of(method), (void *)rec->gearRec);   /* the dispatcher's argument: a gear block here */
    }
}

// FUNCTION: HGSIM 0x1002a10e
void __cdecl Unit_ForEachCallback44(void)
{
    int i;

    for (i = 0; i < g_unitCount; i++) {
        if (UNIT(i)->at044 != 0) {
            Gear_Method(GearMethodRt_Of(UNIT(i)->at044), (void *)UNIT(i)->gearRec);   /* the dispatcher's argument: a gear block here */
        }
    }
}
