#ifndef HG_SIM_VIEW_VIEW_SET_H
#define HG_SIM_VIEW_VIEW_SET_H
#include <stdint.h>
#include "../ai/weapon_select_2.h"

/* ---- view/view_set.c ---- */
/*
 * Copies the 5 dwords at src into each of the 11 slots of 0x14 bytes from
 * g_viewRects, overwrites 32 dwords of the slots with constants, and clears the
 * byte at 0x10185620 + 16 * i for i < 20.
 */
void __cdecl View_SetRects(const ScreenRect *src);

#endif
