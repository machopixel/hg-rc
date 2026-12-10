#include "../misc/group_for.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../data/sim9.h"
#include "group_for.h"

// FUNCTION: HGSIM 0x100128dd
void __cdecl Group_ForEachMember(int group, int low, unsigned value)
{
    int i;

    for (i = 0; i < g_unitCount; i++) {
        UnitPtr rec = PTRTAB(i);

        if (rec->group.s32 == group && (rec->partnerKey.u16 & 0xf000) == 0 && (rec->partnerKey.u16 & 0x200) != 0 &&
            (int)(rec->partnerKey.u16 & 0xff) == low)
            rec->partnerKey.u16 = (uint16_t)(value | 0x200);
    }
}

// FUNCTION: HGSIM 0x10017aa9
void __cdecl Unit_RestoreSpeed(UnitPtr obj)
{
    GearPtr p = obj->gearRec;

    obj->at23e.u32 = p->savedSpeed.u32;
    p->speedMode = 2;
}
