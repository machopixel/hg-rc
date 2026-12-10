/*
 * Functions of HGSIM.DLL in 0x1005xxxx: constant returns and setters of single globals.
 */
#ifndef HG_SIM_UNSORTED_1005_W2F_H
#define HG_SIM_UNSORTED_1005_W2F_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Stores v clamped to 0..0x80 (anything below 1 becomes 0) in the dword 0x10143fbc. */
void __cdecl Light_SetAmbient(int v);
/* With -1 returns the dword 0x10143fd8; otherwise stores v there and returns it. */
int __cdecl Light_Switch(int v);
/* Stores the four arguments in the dwords 0x109b16c4, 0x109b16c8, 0x109b16c0 and 0x109afdcc. */
void __cdecl Light_SetPosition(float a, float b, float c, uint32_t d);
/* Stores a in the dword 0x101668b4. */
void __cdecl Light_SetLevelValue(uint32_t a);

#endif
