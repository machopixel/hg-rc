#ifndef HG_SIM_VIEW_VIEW_LAYOUT_H
#define HG_SIM_VIEW_VIEW_LAYOUT_H
#include <stdint.h>
#include "../input/view_layout.h"

/*
 * Lays out the view `view` for `mode` (nothing happens for a null view): makes
 * mode the current mode, takes its rect from the saved rect at 0x109e8660 (mode
 * 1) or the display rect scaled by View_ScaleRect (other modes), saves it
 * again for mode 1 and into g_viewRects + 0x14 * view[2], scales the three
 * points, lays out the child rects (Rect_ScaleForPane and View_CenterRect for mode 4,
 * else Rect_ScaleToRect), replaces the four indices at +0x7c..+0x88 by the
 * table entries and calls View_Zoom(0).
 */
void __cdecl View_LayoutMode(int mode, void *view);

/* Lays out all 6 views, sets the dwords 0x1015d1ac and 0x1015d098 to 0 and 0x1015d1cc to 1, scales a point of the record at 0x1014c06c and stores 0x1014befc - g_depthOffset in 0x1014bf00. */
void __cdecl View_LayoutAll(void);

/*
 * Changes the dword +0x18 of the current view (unless it is null, the byte
 * at +9 of the structure at 0x1017b8c4 is 0, or the mode is 4): mode 0 copies
 * +0x20 into it, mode 1 halves it (limited to +0x28 from below by +0x24),
 * mode 2 doubles it (limited to +0x24 from above by +0x28); then stores
 * the float (int)(+0x20 / +0x18) at +0x2c.
 */
void __cdecl View_Zoom(int mode);

#endif
