#include "../menu/input_key.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/groups.h"
#include "../data/input.h"
#include "../data/readout.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "gear_count.h"

// FUNCTION: HGSIM 0x1005b7e0
void __cdecl Gear_CountParts(GearPtr obj)
{
    int i, j;

    for (i = 0; i < 0x11; i++) {
        uint32_t d = g_partKinds[i];
        uint32_t count = g_partTables[obj->atbdb.u32].counts[d];

        obj->atb67[i] = (int32_t)count;
        /* obj+0xbdb and the table index are read again on every pass, as the original does */
        for (j = 0; j < (int)count; j++)
            obj->at617[i][j] =
                g_partTables[obj->atbdb.u32].parts[g_partKinds[i]][j];
    }
}

// FUNCTION: HGSIM 0x1005b923
int __cdecl Gear_PartGroup(unsigned kind)
{
    switch (kind) {
    case 8:
        return 7;
    case 9:
    case 10:
        return 3;
    case 11:
    case 12:
        return 4;
    case 13:
    case 14:
    case 15:
    case 16:
        return 2;
    default:
        return 0;
    }
}
