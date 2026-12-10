/*
 * Functions at 0x10072a6b..0x1007e570.
 */
#ifndef HG_SIM_UNSORTED_1007_W7N_H
#define HG_SIM_UNSORTED_1007_W7N_H

#include <stdint.h>
#include "../data/missions.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Walks the list at 0x1015dc14 (next at +0x14) bringing each element's state +4 to the wanted state +8
 * (1: Panel_Open must succeed, 0: Panel_Close); at the first element that is in state 1 calls 0x10075667 with
 * +0xc (unless bit 2 of [+0xc]+4 is set and [0x109e3dac] is non-zero), which clears the wanted state on failure,
 * and stops.
 */
void __cdecl Screen_UpdateAll(void);

#endif
