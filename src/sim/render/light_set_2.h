/*
 * Leaf functions of HGSIM.DLL from 0x100a8943..0x100ac603.
 */
#ifndef HG_SIM_W2G_100A_H
#define HG_SIM_W2G_100A_H

#include <stdint.h>
#include "../data/drawsort.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Returns the old [0x1017d178] and adds 0x10 to it. When the new value + 200
 * is not below [0x1017d174] (unsigned), also sets [0x101c9ea4] = 0.
 */
DrawRecord *__cdecl Scene_SortAlloc(void);

#endif
