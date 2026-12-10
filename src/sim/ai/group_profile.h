/*
 * Functions of HGSIM.DLL around 0x10052000..0x10059000.
 */
#ifndef HG_SIM_UNSORTED_1005_W2H_H
#define HG_SIM_UNSORTED_1005_W2H_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Resets 16 records of the table at g_groups[].leader (stride 0x6c: dwords +0, +8 and
 * +0x18 cleared) and overwrites the 16 records of the table at 0x109b8420
 * (stride 0x74) with the 0x74 bytes at 0x109b68e0.
 */
void __cdecl Group_ResetAll(void);
/* Dword at g_groups[].profile + 0x6c * n for n < 0x10 (signed), 0 otherwise. */
uint32_t __cdecl Group_Profile(int32_t n);
/* 1 when Unit_SideOf(a) == Unit_SideOf(b). */
int __cdecl Unit_SameSide(int a, int b);

#endif
