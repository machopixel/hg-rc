/*
 * Leaf functions of HGSIM.DLL around 0x10090000..0x100a0000.
 */
#ifndef HG_SIM_UNSORTED_1009_W2J_H
#define HG_SIM_UNSORTED_1009_W2J_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Fills the small constant tables at 0x10215af0..0x10217bc0, 0x101d09c0 and 0x1036f050 (loops of simple formulas, see the body). */
void __cdecl Fx_BuildTables(void);

#endif
