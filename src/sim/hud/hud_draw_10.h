/*
 * Two HUD panes of the multiplayer screen, the score and the status text.
 */
#ifndef HG_SIM_UNSORTED_100C_W9B_H
#define HG_SIM_UNSORTED_100C_W9B_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Draws the score "<text [0x101c4c2c]><number [0x10179cac]>" in the pane (word +4 set: visible; +0xf0 -> x, y;
 * +0xec the target) with the font [0x109b9900] of type [0x1014cec4], during a network game that has started
 * ([0x1015ec58], not [0x1015f208], [0x10179cd4], [0x1017e5e0]); releases the font with Name_Release.
 */
void __cdecl Hud_DrawScore(HudPtr pane);
/*
 * Draws the status text of the own unit's block mode +0x50c (1, 2: the text [0x101c4c48]; 6: the text at
 * 0x1017e5f8 after FlashText_Start(3) and mode 0; any other mode: nothing) in colour 0xf of 0x109b9920 (byte
 * +0xe, restored to 9) with the font [0x109b9900], which is released with Name_Release.
 */
void __cdecl Hud_DrawStatusText(HudPtr pane);

#endif
