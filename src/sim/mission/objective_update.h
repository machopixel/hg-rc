/*
 * Functions of HGSIM.DLL around 0x10076000..0x1007e000.
 */
#ifndef HG_SIM_UNSORTED_1007_W2H_H
#define HG_SIM_UNSORTED_1007_W2H_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* g_objectiveTime = signed dword [0x1015dc78] / 0xb5. */
void __cdecl Objective_UpdateTime(void);

#endif
