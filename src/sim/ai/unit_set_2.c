#include "../menu/input_key.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/groups.h"
#include "../data/input.h"
#include "../data/readout.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "unit_set_2.h"

// FUNCTION: HGSIM 0x100526a9
int __cdecl Unit_SetSlot(unsigned index, unsigned value)
{
    int stored = 0;

    if (index < ((u32a)g_unitCount) && value < 8) {
        UNIT(index)->slot.u32 = value;
        stored = 1;
    }
    return stored;
}
