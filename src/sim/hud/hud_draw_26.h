#ifndef HG_SIM_HUD_HUD_DRAW_26_H
#define HG_SIM_HUD_HUD_DRAW_26_H
#include "../data/hudstate.h"
#include <stdint.h>
#include "../util/access.h"
#include "../weapon/gear_explode.h"

/*
 * Calls 0x100a2b8c eight times for the rectangle rect (centre +0/+4, half sizes +8/+0xc, colour +0x1c): the four
 * sides, then lines from the sides to 0 and to [0x109e3de8] / [0x109e3da8].
 */
void __cdecl Hud_DrawBrackets(const RadarBox *box);

#endif
