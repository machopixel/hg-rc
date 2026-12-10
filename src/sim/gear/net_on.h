/*
 * Functions of HGSIM.DLL around 0x10040000..0x10050000.
 */
#ifndef HG_SIM_UNSORTED_1004_W2H_H
#define HG_SIM_UNSORTED_1004_W2H_H

#include "../data/hud.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Bit 12 of word. */
int __cdecl GearWord_Bit12(int word);
/*
 * Dword 0x101116a6 + 0xaa * a, plus the dwords of the 0x98-byte-stride table at
 * 0x10124eac selected by GearWord_Field0Plus6(b), GearWord_Field1Plus9(b) and GearWord_Field2PlusB(b), plus
 * the dword at 0x10126cf4 when GearWord_Bit12(b).
 */
int __cdecl GearStat_Sum1e(int a, int b);

#endif
