/*
 * Small functions of HGSIM.DLL around 0x100100a2 to 0x1001661f.
 */
#ifndef HG_SIM_UNSORTED_1001_W5Z_H
#define HG_SIM_UNSORTED_1001_W5Z_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Returns 0 when Unit_SlotUsable(4) is 0, else the result of the original 0x10016117(4, 2). */
int __cdecl Debug_SelectSlot4b(void);

/* Takes the mode that Debug_FixUnitMode(dword 0x1015d100) gives; for a mode of 0 or more returns the original 0x10010699(mode, 0), else the mode (-1). */
int __cdecl Debug_UnitMode4(void);

#endif
