/*
 * Game functions of HGSIM.DLL around 0x10010000..0x1001ffff.
 */
#ifndef HG_SIM_UNSORTED_1001_W10_H
#define HG_SIM_UNSORTED_1001_W10_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Returns (in st(0)) the float at (obj+0x28)->+0x53c times a factor chosen by obj's kind (dword +0):
 * 3: [0x101110fc], 5 and 8: [0x10111100], 10: [0x101110f8], any other: [0x10111104]; rounded to float. */
float __cdecl Unit_KindSpeedScale(UnitPtr obj);

/* Sets the AI order of obj (+0x1a6 = order): leaves the hold state (+0x1c bit 0x10, record+0x4f0), keeps only bits 1|2 of
 * +0x1ae for the own side (not for order 3), then per order: 0/10/11 stop (+0xd4, control +8; 10/11 hold), 2 a new zone
 * claim (Nav_Add, zone table 0x109a8640) on a timer, 3 throttle off, 4 / 5 / 7 the order helpers, 8 the side's
 * squad check, 13 a flanking point beside the target (Vec_Normalise, Nav_Add -> +0x1a8), 14 slow, 15 the path to the
 * target (Ai_PickEntry). Ends with the AI log line through Crt_SPrintf / Debug_FileText. */
void __cdecl Ai_ExecuteOrder(UnitPtr obj, uint32_t order);

#endif
