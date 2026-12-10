#include "gearflags_bit10.h"
#include "../util/access.h"
#include "../data/camera.h"
#include "../data/force.h"
#include "../data/gear.h"
#include "gearword_field0.h"

/* 1.2's table starts with its size, 0xc0 (1.0's data has 0xe0); Sim_Begin (src/launcher/simrun.c) sets it. */
void W2k_FfTable12(void)
{
    g_forceTable.size = 0xc0;
}

// FUNCTION: HGSIM 0x1004c5b7
int __cdecl GearStat_FlagOneA(void) { return 1; }

// FUNCTION: HGSIM 0x1004cdaf
int __cdecl GearFlags_Bit2(unsigned flags) { return (flags & 0x004) != 0; }

// FUNCTION: HGSIM 0x1004cdc0
int __cdecl GearFlags_Bit3(unsigned flags) { return (flags & 0x008) != 0; }

// FUNCTION: HGSIM 0x1004cdf3
int __cdecl GearFlags_Bit6(unsigned flags) { return (flags & 0x040) != 0; }

// FUNCTION: HGSIM 0x1004ce04
int __cdecl GearFlags_Bit7(unsigned flags) { return (flags & 0x080) != 0; }

// FUNCTION: HGSIM 0x1004ce17
int __cdecl GearFlags_Bit9(unsigned flags) { return (flags & 0x200) != 0; }

// FUNCTION: HGSIM 0x1004ce2a
int __cdecl GearFlags_Bit10(unsigned flags) { return (flags & 0x400) != 0; }

// FUNCTION: HGSIM 0x1004ce3d
int __cdecl GearFlags_Bit11(unsigned flags) { return (flags & 0x800) != 0; }

#define ADD_IF(test, value) \
    do { if (test(flags)) sum += (value); } while (0)   /* a gear option word (data/gear.h) */

// FUNCTION: HGSIM 0x1004ce64
int __cdecl GearStat_FlagSum36(int row, unsigned flags)
{
    uint32_t sum = g_gearTypes[row].at03a;

    ADD_IF(GearFlags_Bit0, g_gearOptionTable.rows[34].at030);
    ADD_IF(GearFlags_Bit1, g_gearOptionTable.rows[35].at030);
    ADD_IF(GearFlags_Bit2, g_gearOptionTable.rows[36].at030);
    ADD_IF(GearFlags_Bit3, g_gearOptionTable.rows[37].at030);
    ADD_IF(GearFlags_Bit4, g_gearOptionTable.rows[38].at030);
    ADD_IF(GearFlags_Bit5, g_gearOptionTable.rows[39].at030);
    ADD_IF(GearFlags_Bit6, g_gearOptionTable.rows[40].at030);
    ADD_IF(GearFlags_Bit7, g_gearOptionTable.rows[41].at030);
    ADD_IF(GearFlags_Bit9, g_gearOptionTable.rows[42].at030);
    ADD_IF(GearFlags_Bit10, g_gearOptionTable.rows[43].at030);
    ADD_IF(GearFlags_Bit11, g_gearOptionTable.rows[44].at030);
    return (int)sum;
}

// FUNCTION: HGSIM 0x1004cfb5
int __cdecl GearStat_FlagSum32(int row, unsigned flags)
{
    uint32_t sum = g_gearTypes[row].at036;

    ADD_IF(GearFlags_Bit0, g_gearOptionTable.rows[34].at024);
    ADD_IF(GearFlags_Bit1, g_gearOptionTable.rows[35].at024);
    ADD_IF(GearFlags_Bit2, g_gearOptionTable.rows[36].at024);
    ADD_IF(GearFlags_Bit3, g_gearOptionTable.rows[37].at024);
    ADD_IF(GearFlags_Bit4, g_gearOptionTable.rows[38].at024);
    ADD_IF(GearFlags_Bit5, g_gearOptionTable.rows[39].at024);
    ADD_IF(GearFlags_Bit6, g_gearOptionTable.rows[40].at024);
    ADD_IF(GearFlags_Bit7, g_gearOptionTable.rows[41].at024);
    ADD_IF(GearFlags_Bit9, g_gearOptionTable.rows[42].at024);
    ADD_IF(GearFlags_Bit10, g_gearOptionTable.rows[43].at024);
    ADD_IF(GearFlags_Bit11, g_gearOptionTable.rows[44].at024);
    return (int)sum;
}

// FUNCTION: HGSIM 0x1004d106
int __cdecl GearStat_FlagSum1e(int row, unsigned flags)
{
    uint32_t sum = g_gearTypes[row].at022;

    ADD_IF(GearFlags_Bit0, g_gearOptionTable.rows[34].at00c);
    ADD_IF(GearFlags_Bit1, g_gearOptionTable.rows[35].at00c);
    ADD_IF(GearFlags_Bit2, g_gearOptionTable.rows[36].at00c);
    ADD_IF(GearFlags_Bit3, g_gearOptionTable.rows[37].at00c);
    ADD_IF(GearFlags_Bit4, g_gearOptionTable.rows[38].at00c);
    ADD_IF(GearFlags_Bit5, g_gearOptionTable.rows[39].at00c);
    ADD_IF(GearFlags_Bit6, g_gearOptionTable.rows[40].at00c);
    ADD_IF(GearFlags_Bit7, g_gearOptionTable.rows[41].at00c);
    ADD_IF(GearFlags_Bit9, g_gearOptionTable.rows[42].at00c);
    ADD_IF(GearFlags_Bit10, g_gearOptionTable.rows[43].at00c);
    ADD_IF(GearFlags_Bit11, g_gearOptionTable.rows[44].at00c);
    return (int)sum;
}
