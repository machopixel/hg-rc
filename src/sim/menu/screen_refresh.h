#ifndef HG_SIM_MENU_SCREEN_REFRESH_H
#define HG_SIM_MENU_SCREEN_REFRESH_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../world/node_turn.h"

/* Refreshes the screen rectangles and points for the display size (g_viewRects table, [0x1014bfe4], [0x1014cb50]),
   the view (View_SetPreset(0), 0x100d2306 and Camera_BuildMatrix on the camera) and the fixed points (Mono_LayoutPoints). */
void __cdecl Screen_RefreshRects(void);

#endif
