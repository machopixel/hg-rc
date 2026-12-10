#ifndef HG_SIM_MENU_MENU_SET_5_H
#define HG_SIM_MENU_MENU_SET_5_H
#include <stdint.h>
#include "../ai/menu_set.h"

/*
 * The three functions below do the same with different constants. For an index below 8 whose record
 * (pointer table 0x109e8b40, found with Unit_FindBySlot) has the value 2 at (record + 0x28) + 0x4f0:
 * dword table 0x1012ff58 [index] = S, then 0x10016117(index, M), M being a code. The second argument is not used.
 */
/* S = 2, M = 0xd. */
void __cdecl Menu_SetState2D(int index, int unused);

/* S = 2, M = 2. */
void __cdecl Menu_SetState22(int index, int unused);

/* S = 4, M = 7. */
void __cdecl Menu_SetState47(int index, int unused);

#endif
