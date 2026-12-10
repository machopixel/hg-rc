#include "../files/table_find.h"
#include "../data/units.h"
#include "../misc/fns_1004.h"
#include "../util/access.h"
#include "../data/state9.h"
#include "group_leader_3.h"
#include "unit_set_7.h"

// FUNCTION: HGSIM 0x10015cf8
void __cdecl Unit_SetPendingOrder(UnitPtr obj, int16_t a, int16_t b, uint8_t d)
{
    (void)d;
    if (obj->at1a0.s16 == 0) {
        obj->at1a0.u16 = (uint16_t)a;
        obj->at1a2 = (uint16_t)b;
    }
}

// FUNCTION: HGSIM 0x10015c0e
int __cdecl Group_LeaderPendingOrder(UnitPtr obj, void *rec)
{
    int16_t index = (int16_t)Group_Leader((int)obj->group.u32);

    if (index != -1)
        Unit_SetPendingOrder((void *)(uintptr_t)PTRTAB(index), (int16_t)U16(rec, 0), (int16_t)obj->selection.u16, U8(rec, 4));
    return 0;
}
