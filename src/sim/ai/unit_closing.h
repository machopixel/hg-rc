/*
 * Functions of HGSIM.DLL in 0x100cxxxx.
 */
#ifndef HG_SIM_UNSORTED_100C_W3T_H
#define HG_SIM_UNSORTED_100C_W3T_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * With the divisor int 0x1015dc80 not zero: returns (float obj+0x268 - float
 * obj+0xd4) / divisor in st(0) and copies the dword obj+0xd4 to obj+0x268.
 * With a zero divisor returns 0.0 and changes nothing.
 */
float __cdecl Unit_ClosingRate(UnitPtr obj);

#endif
