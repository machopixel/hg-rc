#include "gearstat_sum.h"
#include "../data/gear.h"
#include "gearword_field0.h"

/* Row entry plus the five option entries, of one stat column (data/gear.h). */
static int SumFirst(int row, unsigned word, GearStatColumn c)
{
    uint32_t sum = GearType_Column(row, c);

    sum += GearOption_Column((int)GearWord_Field0PlusE(word), c);
    sum += GearOption_Column((int)GearWord_Field1PlusE((int)word), c);
    sum += GearOption_Column((int)GearWord_Field2PlusE((int)word), c);
    sum += GearOption_Column((int)GearWord_Field3Plus16((int)word), c);
    sum += GearOption_Column((int)GearWord_Field4Plus13((int)word), c);
    return (int)sum;
}

static int SumSecond(int row, unsigned word, GearStatColumn c)
{
    uint32_t sum = GearType_Column(row, c);

    sum += GearOption_Column((int)GearWord_Field0Plus18(word), c);
    sum += GearOption_Column((int)GearWord_Field1Plus18((int)word), c);
    sum += GearOption_Column((int)GearWord_Field2Plus18((int)word), c);
    sum += GearOption_Column((int)GearWord_Field3Plus1D((int)word), c);
    sum += GearOption_Column((int)GearWord_Field4Plus20((int)word), c);
    return (int)sum;
}

// FUNCTION: HGSIM 0x1004c6f5
int __cdecl GearStat_SumFirst_2e(int row, unsigned word)
{
    return SumFirst(row, word, GEAR_COL_032);
}

// FUNCTION: HGSIM 0x1004c785
int __cdecl GearStat_SumFirst_1e(int row, unsigned word)
{
    return SumFirst(row, word, GEAR_COL_022);
}

// FUNCTION: HGSIM 0x1004c815
int __cdecl GearStat_SumFirst_22(int row, unsigned word)
{
    return SumFirst(row, word, GEAR_COL_026);
}

// FUNCTION: HGSIM 0x1004ca99
int __cdecl GearStat_SumSecond_3a(int row, unsigned word)
{
    return SumSecond(row, word, GEAR_COL_03E);
}

// FUNCTION: HGSIM 0x1004cb29
int __cdecl GearStat_SumSecond_3e(int row, unsigned word)
{
    return SumSecond(row, word, GEAR_COL_042);
}

// FUNCTION: HGSIM 0x1004cbb9
int __cdecl GearStat_SumSecond_1e(int row, unsigned word)
{
    return SumSecond(row, word, GEAR_COL_022);
}

// FUNCTION: HGSIM 0x1004cc49
int __cdecl GearStat_SumSecond_22(int row, unsigned word)
{
    return SumSecond(row, word, GEAR_COL_026);
}
