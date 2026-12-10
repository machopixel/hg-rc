/*
 * Functions of HGSIM.DLL at 0x100ce983 (a HUD text block).
 */
#ifndef HG_SIM_UNSORTED_100C_W9E_H
#define HG_SIM_UNSORTED_100C_W9E_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Draws a text (pane, x, y, font, text, colours at 0x109b9920): 8-bit, 16-bit and double-byte versions. */
typedef void(__cdecl *W9eDrawTextFn)(void *pane, int32_t x, int32_t y, void *font, const char *text, void *colours);

/* ---- hud/hud_draw_16.c ---- */
/*
 * Draws the message block of the HUD `hud` (pane at +0xec, position pair at +0xf0) when it is shown (word +4)
 * and there is a mode [0x1015f208] or a chat target [0x10151d50] != -2, with the font [0x109b9900] (released
 * with Name_Release at the end): the mode line (1: "<prefix><name of unit 0x1015ef18> <label>", colour 7 when
 * Unit_SideOf of that unit is set; 2 and 3: fixed texts), then for the chat target -1 the text [0x101c4c18]
 * underlined and the texts for the state byte +0xa of [0x1017b8c4], for a target 0..7 that is a live unit
 * (dword +0 == 1, word +0x1c without 0x4800; the own unit index maps to -2 and ends the function without the
 * release) its name underlined and [0x101c4c20], and finally the input line 0x1015dba0 in a box with the
 * cursor " " after its width (Text_Width). The text colour byte 0x109b992e is set around every text.
 */
void __cdecl Hud_DrawMessageBlock(HudPtr hud);

#endif
