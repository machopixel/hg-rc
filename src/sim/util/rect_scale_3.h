#ifndef HG_SIM_UTIL_RECT_SCALE_3_H
#define HG_SIM_UTIL_RECT_SCALE_3_H
#include <stdint.h>
#include "../view/screen_types.h"
#include "../hud/pane_in.h"

/*
 * Scales a rect to a 320 x 200 screen: x0 and x1 times 319, y0 and y1 times
 * 199 (16.16 products, rounded). Then y0 and y1 are multiplied by the float
 * v / 0.8333333 and truncated to ints. Returns rect.
 */
ScreenRect *__cdecl Rect_ScaleForPane(ScreenRect *rect, float v);

#endif
