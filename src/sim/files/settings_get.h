/*
 * Functions of HGSIM.DLL in 0x1009xxxx.
 */
#ifndef HG_SIM_UNSORTED_1009_W2F_H
#define HG_SIM_UNSORTED_1009_W2F_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Returns Light_Switch(-1), the dword 0x10143fd8 (the argument is unused). */
int __cdecl Settings_GetLights(int unused);
/* Calls Light_Switch(b), then stores b at +0x2c of the structure pointed to by the dword 0x1015d1b8. Returns b. The first argument is unused. */
int __cdecl Settings_SetLights(int unused, int b);

#endif
