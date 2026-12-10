#ifndef HG_SIM_HUD_HUD_DRAW_21_H
#define HG_SIM_HUD_HUD_DRAW_21_H
#include "../util/access.h"
#include <stdint.h>
#include "../mission/objective_evaluate.h"

/* ---- hud/hud_draw_21.c ---- */
/*
 * Like Hud_DrawPaneRect (hud/cockpit_load_2.c) with Anim_FrameRectAlt(1, pair) and nothing done when it gives no
 * rectangle: for an
 * object with word +4 set and dword +0x30 not 0, 1 or 2 that has a pair +0xf4, resets the pair unless dword
 * +0xf8 is 0, 3 or 4, and with a rectangle swaps it into the entry g_viewRects + dword +0xc * 0x14 and the record
 * +0xec around 0x100782a9(obj). Then dword +0xf8 = [0x109e89d8].
 */
void __cdecl Hud_DrawPanelFrame(HudPtr obj);

#endif
