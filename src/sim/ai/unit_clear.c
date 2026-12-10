#include "unit_clear.h"
#include "../data/units.h"
#include "../net/net_send.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../crt/str_compare.h"
#include "../util/value_start.h"

// FUNCTION: HGSIM 0x1002a2f6
void __cdecl Unit_ClearRecord(UnitPtr rec)
{
    rec->kind.u32 = 0;
    rec->number.u32 = 0;
    rec->group.u32 = 0;
    rec->slot.u32 = 0;
    rec->driver.u32 = 0;
    rec->flags.u16 = 0;
    rec->flags.u32 &= 0xffffu;   /* the flag word's upper half cleared (+0x1e in 1.0) */
    rec->at020.u32 = 0;
    rec->at024 = 0xffffffffu;
    rec->gearRec = 0;
    rec->at02c = 0;
    rec->at030 = 0;
    rec->at034 = 0;
    rec->at038 = 0;
    rec->at03c = 0;
    rec->at040 = 0;
    rec->at044 = 0;
    rec->node = 0;
    rec->at04c = 0;
    rec->at050 = 0;
    rec->control = 0;
    rec->at16c = 0;
    rec->posZ.u32 = 0;
    rec->posY.u32 = 0;
    rec->posX.u32 = 0;
    rec->at06c.u32 = 0;
    rec->heading.u32 = 0;
    rec->at064.u32 = 0;
    rec->at078 = 0;
    rec->at074.u32 = 0;
    rec->at070.u32 = 0;
    rec->at07c.u32 = 0;
    rec->at080 = 0;
    rec->at084.u32 = 0xffffffffu;
    rec->at088 = 0;
    rec->at08c = 0;
    rec->animFlags.u32 = 0;
    rec->at094.u32 = 0;
    rec->at098 = 0;
    rec->at0a8 = 0;
    Value_StartTimed(&rec->range.time, 50000, 50000, 0.2);
    Value_StartTimed(&rec->rangeNext.time, 50000, 50000, 20.0);
    rec->at0cc.u32 = 0;
    rec->at0d0.u32 = 0;
    rec->targetRange.u32 = 0;
    rec->targetRange2.u32 = 0;
    rec->at0e4.u32 = 0;
    rec->at0e0.u32 = 0;
    rec->at0dc.u32 = 0;
    rec->at0e8.u32 = 0;
    rec->at0ec = 0;
    rec->selection.u32 = 0xffffffffu;
    rec->at0f4 = 0;
    rec->at0f8 = 0;
    rec->at0fc = 0;
    rec->at100 = 0;
    rec->at0e4.u32 = 0;
    rec->at0e0.u32 = 0;
    rec->at104 = 0;
    rec->at110.u32 = 0;
    rec->at114 = 0;
    rec->navSelection.u32 = 0xffffffffu;
    rec->at11c = 0;
    rec->at120 = 0;
    Mem_Fill(rec->name, 0, sizeof(rec->name));
    rec->effectNumber.u32 = 0x80000000u;
}
