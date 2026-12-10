#ifndef HG_SIM_VIEW_VIEW_DRAW_H
#define HG_SIM_VIEW_VIEW_DRAW_H
#include <stdint.h>
#include "screen_types.h"
#include "../hud/fx_draw.h"
#include "../libm/hg_math.h"

/* View_SwitchMode, then View_DrawWithTarget when the word +6 of [0x109e88e0] is set, else View_DrawCamera. */
void __cdecl View_Draw(void);

/*
 * Draws the camera view of mode [0x1015d1ac] (view record 0x1014c4c8[mode]: pane +0, slot +8, scale +0x18, info
 * +0x74, end callback +0x7c): copies the pane's 5 dwords to g_viewRects + slot * 0x14, puts the camera at the
 * player's node position ([0x1015da24] = 0) or the camera's, with heading from the mode, renders (Camera_PushOverride
 * .. Camera_PopOverride; mode 4 sets the display routines 0x1014cb40 / 48 / 4c and renders the scene through the
 * level-of-detail update) and draws the compass needles (Hud_DrawCompassNeedles) and the view's parts.
 */
void __cdecl View_DrawCamera(void);

/* As View_DrawCamera for mode 4 into the given pane (mode restored after; left at 4 when the view is missing). */
void __cdecl View_DrawMap(ScreenRect *pane);

/* The timed switching between the views of the record +0x14 of the current view (state [g_viewBlink.state]). */
void __cdecl View_BlinkTick(void);

/* Draws the current view (View_DrawCamera) and, now and then for a view with a target, the target's picture. */
void __cdecl View_DrawWithTarget(void);

#endif
