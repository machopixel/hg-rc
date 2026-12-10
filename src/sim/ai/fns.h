/*
 * Functions of HGSIM.DLL from around 0x10008000..0x1000f000.
 */
#ifndef HG_SIM_UNSORTED_1000_H
#define HG_SIM_UNSORTED_1000_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * obj[0x28] and the entry of the table at 0x109e8b40 selected by [0x1017b8c8]
 * point to records with a 16-bit word at +0x560. Sets bit 0x80 of the first
 * record's word when Rand_Mod(100) < obj[0x1e8], and again when obj[0] is
 * 8 or 5.
 */
void __cdecl Ai_RandomHold(UnitPtr obj);
/* -1 for a null obj; else 1 when obj[0xf0] has bit 0x200 and Unit_IsVehicleKind says so for the first dword of table entry (obj[0xf0] & 0xff), else 0. */
int32_t __cdecl Target_IsVehicle(UnitPtr obj);

#endif
