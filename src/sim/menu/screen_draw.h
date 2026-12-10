#ifndef HG_SIM_MENU_SCREEN_DRAW_H
#define HG_SIM_MENU_SCREEN_DRAW_H
#include <stdint.h>
#include "../misc/menu_key.h"
#include "../util/access.h"

/*
 * Runs 0x10007890, 0x100d3491 and 0x100d33ec; then, when [0x109e3dac] is set, calls slot 0x20 of the
 * table at [0x1015e68c] with (rect left + 1, top + 1, right, bottom) of the rectangle at 0x109e3e04, copies the five
 * dwords at 0x1015e518 to 0x109e3e00 and clears the flag; otherwise calls slot 0x18 when [0x1017b920] is set.
 */
void __cdecl Screen_DrawOverlays(void);

#endif
