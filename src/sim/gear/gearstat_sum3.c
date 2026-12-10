#include "gearstat_sum3.h"
#include "../data/gear.h"
#include "gearword_field0.h"

static int Sum3(int row, unsigned word, GearStatColumn c)
{
    uint32_t sum = GearType_Column(row, c);

    sum += GearOption_Column((int)GearWord_Field0Plus6(word), c);
    sum += GearOption_Column((int)GearWord_Field1Plus9((int)word), c);
    sum += GearOption_Column((int)GearWord_Field2PlusB((int)word), c);
    return (int)sum;
}

static int Sum1(int row, int word, GearStatColumn c)
{
    uint32_t sum = GearType_Column(row, c);

    sum += GearOption_Column((int)GearWord_High(word), c);
    return (int)sum;
}

// FUNCTION: HGSIM 0x1004c085
int __cdecl GearStat_Sum3_2e(int row, unsigned word) { return Sum3(row, word, GEAR_COL_032); }

// FUNCTION: HGSIM 0x1004c161
int __cdecl GearStat_Sum3_3a(int row, unsigned word) { return Sum3(row, word, GEAR_COL_03E); }

// FUNCTION: HGSIM 0x1004c1c1
int __cdecl GearStat_Sum3_3e(int row, unsigned word) { return Sum3(row, word, GEAR_COL_042); }

// FUNCTION: HGSIM 0x1004c297
int __cdecl GearStat_Sum3_22(int row, unsigned word) { return Sum3(row, word, GEAR_COL_026); }

// FUNCTION: HGSIM 0x1004c3ad
int __cdecl GearStat_Sum1_3e(int row, int word) { return Sum1(row, word, GEAR_COL_042); }

// FUNCTION: HGSIM 0x1004c4a1
int __cdecl GearStat_Sum1_1e(int row, int word) { return Sum1(row, word, GEAR_COL_022); }

// FUNCTION: HGSIM 0x1004c4d1
int __cdecl GearStat_Sum1_22(int row, int word) { return Sum1(row, word, GEAR_COL_026); }
