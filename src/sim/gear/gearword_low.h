/*
 * Functions around 0x10047fe0..0x1004d26d: a byte table, a 3-byte translation through a table and a family of
 * thresholds applied to the low 16 bits of a word (GearWord_Low).
 */
#ifndef HG_SIM_UNSORTED_1004_W2L_H
#define HG_SIM_UNSORTED_1004_W2L_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The low 16 bits of word (the other two functions below take the same value). */
uint32_t __cdecl GearWord_Low(uint32_t word);
/* Up to 0x3b6 the value itself; above it 0x3b6 + 10 * ((value - 0x3b6) / 0x32), value = GearWord_Low(word). */
int __cdecl GearWord_LowScaled(uint32_t word);
/* 0 below 0x258, 1 below 0x2ee, 2 below 0x3b6, else 3 (value = GearWord_Low(word)). */
int __cdecl GearWord_LowBand(uint32_t word);
/*
 * base = dword at 0x10124ec4 + 0x98 * GearWord_High(word). With value = GearWord_Low(word): base + 1 below
 * 0x190, base below 0x258, base - 1 below 0x2ee, base - 2 below 0x3b6, else base - 3.
 */
int __cdecl GearStat_LowAdjusted(uint32_t word);
/* Returns 1. */
int __cdecl GearStat_FlagOneB(void);
/* The dword at 0x101116b2 + 0xaa * index (same as GearType_Value2a). */
int __cdecl GearType_Value2aB(int index);
/* The low 16 bits of word (same as GearWord_Low). */
uint32_t __cdecl GearWord_LowB(uint32_t word);

#endif
