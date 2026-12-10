#ifndef HG_SIM_MENU_SCREEN_ALLOC_H
#define HG_SIM_MENU_SCREEN_ALLOC_H
#include <stdint.h>
#include "../gear/screen_alloc.h"

/*
 * Allocates the zero-filled 0x18-byte record at [0x109e3da4] (dwords: [0x1017b918], [0x1017b91c], 1, 0x100, 1, 0)
 * and sets the dwords 0x109e3de4 (product of the two), 0x109e3de8, 0x109e3da8, 0x109e3e14 and 0x109e3de0 (the two
 * minus one), 0x109e3e18 and 0x109e3e1c (the two halved, signed division). Returns 1, 0 when the allocation fails.
 */
int __cdecl Screen_AllocMode(void);

/*
 * Screen_AllocMode, then Screen_NearestMode and Camera_SetAspect on its record, builds the 5-dword rectangle at 0x109e3e00
 * (pointer 0x109e3e20, 0, 0, width - 1, height - 1) and copies it to 0x1015e518, then View_SetRects on it and
 * Cheat_ResetTranslate, and sets [0x1015e538] = 1. Returns 1, or 0 when Screen_AllocMode failed (nothing else touched).
 */
int __cdecl Screen_SetupViewport(void);

#endif
