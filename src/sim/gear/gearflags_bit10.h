/*
 * Leaf functions around 0x10044311..0x1004e582.
 */
#ifndef HG_SIM_UNSORTED_1004_W2K_H
#define HG_SIM_UNSORTED_1004_W2K_H

#include <stdint.h>
#include "../misc/fns_1004.h"

/* Sets the size dword of the force-feedback table to 1.2's 0xc0 (called by Sim_Begin, src/launcher/simrun.c). */
void W2k_FfTable12(void);

/* Returns 1. */
int __cdecl GearStat_FlagOneA(void);

/* Whether bit 2, 3, 6, 7, 9, 10, 11 of a flag word is set (the bits 0, 1, 4, 5 are GearFlags_Bit0.. in fns.h). */
int __cdecl GearFlags_Bit2(unsigned flags); /* 0x004 */
int __cdecl GearFlags_Bit3(unsigned flags); /* 0x008 */
int __cdecl GearFlags_Bit6(unsigned flags); /* 0x040 */
int __cdecl GearFlags_Bit7(unsigned flags); /* 0x080 */
int __cdecl GearFlags_Bit9(unsigned flags); /* 0x200 */
int __cdecl GearFlags_Bit10(unsigned flags); /* 0x400 */
int __cdecl GearFlags_Bit11(unsigned flags); /* 0x800 */

/*
 * The three functions below start from the dword at base + row * 0xaa (base
 * 0x101116be, 0x101116ba, 0x101116a6) and add one dword of the data for each
 * of the flag bits 0, 1, 2, 3, 4, 5, 6, 7, 9, 10, 11 that is set (bit 8 is not
 * looked at).
 */
int __cdecl GearStat_FlagSum36(int row, unsigned flags);
int __cdecl GearStat_FlagSum32(int row, unsigned flags);
int __cdecl GearStat_FlagSum1e(int row, unsigned flags);

#endif
