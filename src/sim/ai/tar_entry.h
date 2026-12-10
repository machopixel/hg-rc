/*
 * Two small functions around 0x100c3700..0x100c7000.
 */
#ifndef HG_SIM_UNSORTED_100c_W2I_H
#define HG_SIM_UNSORTED_100c_W2I_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * obj[0x54] points to a record: byte +0x21 = the low byte of value, byte +0x22
 * = 1 when the low 16 bits of value are 0, else 0.
 */
void __cdecl Unit_SetJumpjetForward(UnitPtr obj, int value);

#endif
