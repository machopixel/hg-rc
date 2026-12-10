#ifndef HG_SIM_MENU_SCREEN_FREE_H
#define HG_SIM_MENU_SCREEN_FREE_H
#include <stdint.h>
#include "../input/input_setup.h"

/*
 * Walks the list whose head is the dword [0x1015dc14] (next pointer at +0x14): for every node
 * 0x10075124(node), then HeapFree(game heap, 1, node). Then clears [0x1015dc14] and [0x1015dc10].
 */
void __cdecl Screen_FreeKeys(void);

#endif
