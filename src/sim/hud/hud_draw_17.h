#ifndef HG_SIM_HUD_HUD_DRAW_17_H
#define HG_SIM_HUD_HUD_DRAW_17_H
#include "../util/access.h"
#include <stdint.h>
#include "../ai/hud_draw_2.h"

/* ---- hud/hud_draw_17.c ---- */
/*
 * Draws the mission list of star [g_ownSide] (g_missions.sides[star])
 * at pos (x, y) on obj's surface (+0xec) with `font`: only the FIRST entry with byte +0x74 set, byte +0 not 5
 * or 6 and dword +0x75 set is drawn (the loop leaves after it): x is reset to obj's +0xb4, the label by the
 * kind byte +1 (1: [0x101c4994]; 2: [0x101c4994]
 * when exactly one active entry exists and it has kind 2 ([0x1015ec58] set and byte +0xa of [0x1017b8c4] clear),
 * else [0x101c498c]; 8: [0x101c49a8]; others [0x101c4988]) is drawn and x advanced by Text_Width, then the text
 * +0xad: shorter than [0x10151d60 + 4 * [0x101c64f0]] on one line (y unchanged), else cut after that many
 * characters (at the last space of that part when the next character is not a space) and the rest a line
 * (0x100ecce0(font)) lower, after which x, y are put back and y advanced by one line. Byte [0x109b992e] is 4
 * around the label, 0xc around the text and 9 after.
 */
void __cdecl Hud_DrawMissionList(HudPtr obj, int32_t *pos, void *font);

#endif
