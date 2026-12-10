#include "../data/unitactions.h"
#include "unit_has.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/missions.h"
#include "../data/hud.h"

// FUNCTION: HGSIM 0x10013fe1
unsigned __cdecl Action_ResolveKey(unsigned sel, unsigned b, unsigned c, unsigned d)
{
    unsigned short result = (unsigned short)sel;

    if ((sel & 0xFFFF) == 0x40)
        result = (unsigned short)b;
    else if ((sel & 0xFFFF) == 0x25)
        result = (unsigned short)c;
    else if ((sel & 0xFFFF) == 0x2a)
        result = (unsigned short)d;
    return result;
}

// FUNCTION: HGSIM 0x100155b7
int __cdecl Unit_HasActionKey(UnitPtr obj, int key)
{
    int i, j;

    for (i = 0; i < 3; i++) {
        const ActionSet *list = obj->actionSets[i];

        if (list == 0)
            continue;
        for (j = 0; j < (int16_t)ASET(list)->count; j++) {
            if (ASET_STATE(list, j)->state == (int16_t)key)
                return 1;
        }
    }
    return 0;
}

// FUNCTION: HGSIM 0x10015cd2
int __cdecl Unit_IdOf(unsigned index)
{
    UnitPtr record = PTRTAB(index);

    if (record == 0)
        return -1;
    return record->slot.s32;
}
