/*
 * Functions of HGSIM.DLL in 0x1001xxxx.
 */
#ifndef HG_SIM_UNSORTED_1001_W2F_H
#define HG_SIM_UNSORTED_1001_W2F_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * obj+0x180 = the two words at obj+0x1a6 (low half) and obj+0x1aa (high half);
 * obj+0x198 (a word, the number of values at +0x180) becomes 1 when it was 0.
 * Returns 1. The second argument is unused.
 */
int __cdecl Unit_PushOrder(UnitPtr obj, void *unused);

#endif
