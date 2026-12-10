/*
 * Functions of HGSIM.DLL in 0x1004xxxx.
 */
#ifndef HG_SIM_UNSORTED_1004_W3T_H
#define HG_SIM_UNSORTED_1004_W3T_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* When set (by Sim_Begin), Palette_SetBrightness also rebuilds the 3D texture palette (Palette_Load0). */
extern int g_simLiveBrightness;

/*
 * a / b (ints, as float) compared with fixed limits. Returns in st(0): 0.25
 * above 1.26, else 0.5 above 1.2, 0.6 above 1.15, 0.75 above 1.1, else 1.0.
 */
float __cdecl GearStat_RatioFactor(int a, int b);

/* a / b (ints, as float): -3 when a == b, -2 from 0.75 up, -1 from 0.5 up, else 0. */
int __cdecl GearStat_RatioLevel(int a, int b);

/*
 * Table 0xaa bytes per `index` (dword at +0x101116b2) plus the dwords at +0 of the
 * 0x98-byte table 0x10124eb8, selected by the three fields of the packed word
 * (GearWord_Field0Plus6, GearWord_Field1Plus9, GearWord_Field2PlusB); as float times the three floats at
 * +4 of the same selected entries (0x10124ebc), each product rounded to
 * float, the last one truncated.
 */
int __cdecl GearStat_SumOptions18(int index, int word);

/*
 * The dword at 0x101116ba + 0xaa * index plus the dwords at +0 of the three
 * entries of the table 0x10124ec4 (stride 0x98) selected by the fields of
 * `word`, plus GearStat_RatioLevel(ratio, the dword at 0x101116ae + 0xaa * index).
 */
int __cdecl GearStat_SumOptions24(int index, int word, int ratio);

/* Adds a step to p[0] (or sets it to 1) from two ratios c / d and a / b that are compared with the thresholds at 0x10126ec0..0x10126f00. */
void __cdecl GearStat_StepRatio(int32_t *p, int a, int b, int c, int d);

/* A step (0, -2 .. -6 or -8) chosen by the ratio a / b against the thresholds at 0x10126ec0..0x10126ee8. */
int __cdecl GearStat_RatioStep(int a, int b);

#endif
