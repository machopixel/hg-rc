/*
 * Functions of HGSIM.DLL in 0x1001xxxx.
 */
#ifndef HG_SIM_UNSORTED_1001_W5Y_H
#define HG_SIM_UNSORTED_1001_W5Y_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Stores (short)value at obj+0xf0 and returns whether Unit_ApplySelection(obj) is greater than 0. */
int __cdecl Unit_SetTargetKey(UnitPtr obj, short value);

#endif
