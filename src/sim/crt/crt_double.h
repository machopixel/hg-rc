/*
 * C runtime helpers of HGSIM.DLL (0x101003d0..0x1010b5a0). The names carry the original address because the DLL
 * holds several copies of such helpers.
 */
#ifndef HG_SIM_W2G_1010_H
#define HG_SIM_W2G_1010_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* |value|; same as Math_AbsInt_100fd100. */
int __cdecl Math_AbsInt_101003d0(int value);

#endif
