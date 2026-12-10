/*
 * Functions around 0x10087a43..0x10087b41 that set the globals of the cell grid (see cell_link.c). The list functions
 * of the same range are in world/cell_insert.h.
 */
#ifndef HG_SIM_UNSORTED_1008_W2L_H
#define HG_SIM_UNSORTED_1008_W2L_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Stores fixed values into the 32 dwords g_world.ringOffsets..g_world.single +0xf34 (see the code for the pattern of 0, 1 and -1). */
void __cdecl World_InitRings(void);

#endif
