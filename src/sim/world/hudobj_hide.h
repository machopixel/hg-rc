/*
 * Functions of HGSIM.DLL around 0x10028000..0x1002e000.
 */
#ifndef HG_SIM_UNSORTED_1002_W2H_H
#define HG_SIM_UNSORTED_1002_W2H_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Returns 0; all four arguments are ignored. */
int __cdecl Collide_KindPointNone(const void *a, uint32_t b, uint32_t c, uint32_t d);
/* Sets obj[0x34] = state, then calls Cell_Hide(obj) when state is 4 and Cell_RelinkFlagged(obj) otherwise. */
void __cdecl Obj_SetCellState(MdlPtr obj, int32_t state);

#endif
