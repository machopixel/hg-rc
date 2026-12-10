/*
 * Table lookups that combine a packed word's fields (GearWord_Field0Plus6, GearWord_Field1Plus9,
 * GearWord_Field2PlusB, GearWord_High) with two fixed-stride tables: records of 0xaa bytes from 0x101116a0 and
 * records of 0x98 bytes from 0x10124ea0.
 */
#ifndef HG_SIM_UNSORTED_1004_W2B_H
#define HG_SIM_UNSORTED_1004_W2B_H

#include "../misc/fns_1004.h"
#include "../misc/fns.h"
#include "../view/view.h"

/* t1[row].f + t2[nibble0(word)].g + t2[nibble1(word)].g + t2[nibble2(word)].g */
int __cdecl GearStat_Sum3_2e(int row, unsigned word);
int __cdecl GearStat_Sum3_3a(int row, unsigned word);
int __cdecl GearStat_Sum3_3e(int row, unsigned word);
int __cdecl GearStat_Sum3_22(int row, unsigned word);
/* t1[row].f + t2[word >> 16].g */
int __cdecl GearStat_Sum1_3e(int row, int word);
int __cdecl GearStat_Sum1_1e(int row, int word);
int __cdecl GearStat_Sum1_22(int row, int word);

#endif
