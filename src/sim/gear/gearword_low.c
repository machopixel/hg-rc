#include "gearword_low.h"
#include "../misc/fns_1004.h"
#include "../util/access.h"
#include "../data/gear.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "gearword_field0.h"

// FUNCTION: HGSIM 0x1004c318
uint32_t __cdecl GearWord_Low(uint32_t word)
{
    return word & 0xffff;
}

// FUNCTION: HGSIM 0x1004c325
int __cdecl GearWord_LowScaled(uint32_t word)
{
    int value = (int)GearWord_Low(word);

    if (value <= 0x3b6)
        return value;
    return (value - 0x3b6) / 0x32 * 10 + 0x3b6;
}

// FUNCTION: HGSIM 0x1004c3dd
int __cdecl GearWord_LowBand(uint32_t word)
{
    int value = (int)GearWord_Low(word);

    if (value < 0x258)
        return 0;
    if (value < 0x2ee)
        return 1;
    if (value < 0x3b6)
        return 2;
    return 3;
}

// FUNCTION: HGSIM 0x1004c426
int __cdecl GearStat_LowAdjusted(uint32_t word)
{
    int value = (int)GearWord_Low(word);
    uint32_t base = g_gearOptionTable.rows[GearWord_High((int)word)].at024;

    if (value < 0x190)
        return (int)(base + 1u);
    if (value < 0x258)
        return (int)base;
    if (value < 0x2ee)
        return (int)(base - 1u);
    if (value < 0x3b6)
        return (int)(base - 2u);
    return (int)(base - 3u);
}

// FUNCTION: HGSIM 0x1004c95b
int __cdecl GearStat_FlagOneB(void)
{
    return 1;
}

// FUNCTION: HGSIM 0x1004ce50
int __cdecl GearType_Value2aB(int index)
{
    return (int)g_gearTypes[index].at02e;
}

// FUNCTION: HGSIM 0x1004d26d
uint32_t __cdecl GearWord_LowB(uint32_t word)
{
    return word & 0xffff;
}
