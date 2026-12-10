/*
 * Game functions of HGSIM.DLL around 0x10050000..0x1005ffff that read uninitialised stack in the original; converted
 * with fixed start values.
 */
#ifndef HG_SIM_UNSORTED_1005_W12_H
#define HG_SIM_UNSORTED_1005_W12_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

#endif