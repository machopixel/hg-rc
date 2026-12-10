/*
 * Functions at 0x10089e91..0x1008e9af. A scene object's placement in the 9 x 9 cell grid (0x10089e91), the start-up
 * screens of 0x1008b6a0 / 0x1008b78f and the HUD helpers that measure, frame and underline text, tile a shape over a
 * pane and turn angles or points into pane coordinates.
 */
#ifndef HG_SIM_UNSORTED_1008_W8X_H
#define HG_SIM_UNSORTED_1008_W8X_H

#include <stdint.h>
#include "../view/screen_types.h"
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library fmod (result in st(0)). */
#define W8X8_CALL_100fcb30 hg_fmod

/* Tiles shape `number` over the pane (as many as fit from (0, 0), rounded up). */
void __cdecl Pane_TileShape(ScreenRect *pane, void *shape, uint32_t number);
/*
 * The angle fmod(fmod(angle, 360) + [0x1012b918], 360) as a point on the pane's frame (Pane_FitRatio with the
 * half size, quadrant bits from the angle and the slope -Math_SlopeOrOne(sin(a + 90), sin(a) * camera +0x44)).
 * Returns out.
 */
int32_t *__cdecl Pane_AnglePoint(const ScreenRect *rect, float angle, int32_t *out);
/* The direction from the pane centre to `pt` as 0x1008ec46(rect, centre, quadrant bits, slope, out). Returns out. */
int32_t *__cdecl Pane_DirectionTo(const ScreenRect *rect, const int32_t *pt, int32_t *out);

#endif
