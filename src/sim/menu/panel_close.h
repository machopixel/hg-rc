#ifndef HG_SIM_MENU_PANEL_CLOSE_H
#define HG_SIM_MENU_PANEL_CLOSE_H
#include <stdint.h>
#include "../mission/panel_close.h"

struct ScreenKey;
/*
 * Releases the block obj+0xc: the names at +0x10, +0x1c (table [0x1014cec0]) and +0x44 (table [0x1014cec4]) whose
 * flags at +0x14, +0x20 and +0x48 are set go through 0x100bb2b0 and their flag is cleared; 0x1005571d runs when bit 0
 * of +4 is set. Then clears obj+0xc and decrements [0x1015dbcc].
 */
void __cdecl Panel_Close(struct ScreenKey *obj);

#endif
