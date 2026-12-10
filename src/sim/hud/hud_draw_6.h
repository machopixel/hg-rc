/*
 * Functions at 0x10051a36..0x1005346f (a shaded bar drawn with lines, white-space trimming).
 */
#ifndef HG_SIM_UNSORTED_1005_W7M_H
#define HG_SIM_UNSORTED_1005_W7M_H
#include "../util/access.h"
#include "../ai/hud_draw.h"

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif


/*
 * The target readout pane: name / status text of the player's target (kind 0x100 / 0x200 / 0x400 by the target word
 * +0xf0 of the player's record), its range ("%2.2fk" above 1000, else "%3ldm") in a colour by its side, and, when the
 * target projects on screen, a box around it with the range text beside it (lines with 0x100ef727 / 0x100e86a1);
 * off screen the text goes to the fixed corner. The pane's method +0x114 sets its texts. For a target kind other
 * than 0x200 / 0x400, and for 0x400 without its object, the position, size and rank start at 0 (the original uses
 * uninitialised locals there).
 */
void __cdecl Hud_DrawTargetPane(HudPtr pane);

#endif
