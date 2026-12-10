#include "net_on.h"
#include "../misc/fns_1004.h"
#include "../util/access.h"
#include "../data/groups.h"
#include "../data/hud.h"
#include "../data/gear.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "gearword_field0.h"

// FUNCTION: HGSIM 0x1004bfa9
int __cdecl GearWord_Bit12(int word)
{
    return (word >> 12) & 1;
}

// FUNCTION: HGSIM 0x1004c221
int __cdecl GearStat_Sum1e(int a, int b)
{
    uint32_t sum = g_gearTypes[a].at022;

    sum += g_gearOptionTable.rows[GearWord_Field0Plus6((unsigned)b)].at00c;
    sum += g_gearOptionTable.rows[GearWord_Field1Plus9(b)].at00c;
    sum += g_gearOptionTable.rows[GearWord_Field2PlusB(b)].at00c;
    if (GearWord_Bit12(b) != 0)
        sum += g_gearOptionTable.row51.at00c;
    return (int)sum;
}
