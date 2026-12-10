/*
 * Functions of HGSIM.DLL around 0x1004c6f5..0x1004cc49 that call the nibble accessors of fns.h: each adds one entry
 * of a 0xaa-stride table row to five entries of a 0x98-stride table, the entries chosen by the five fields of a
 * packed word.
 */
#ifndef HG_SIM_UNSORTED_1004_W2C_H
#define HG_SIM_UNSORTED_1004_W2C_H

#include "../misc/fns_1004.h"

/* Group using GearWord_Field0PlusE/73/84/95/a6. */
int __cdecl GearStat_SumFirst_2e(int row, unsigned word);
int __cdecl GearStat_SumFirst_1e(int row, unsigned word);
int __cdecl GearStat_SumFirst_22(int row, unsigned word);
/* Group using GearWord_Field0Plus18/17/28/39/4a. */
int __cdecl GearStat_SumSecond_3a(int row, unsigned word);
int __cdecl GearStat_SumSecond_3e(int row, unsigned word);
int __cdecl GearStat_SumSecond_1e(int row, unsigned word);
int __cdecl GearStat_SumSecond_22(int row, unsigned word);

#endif
