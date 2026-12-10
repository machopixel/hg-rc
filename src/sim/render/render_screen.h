/*
 * renderer-facing: screen-space tests and projection with the viewport values stored at 0x10185bd0..0x10185bf4, a
 * plugin Render call that takes raw pixels, and the call of the registered polygon callback. The x87 arithmetic of
 * the original is done in double here.
 */
#ifndef HG_SIM_RENDER_W3R_H
#define HG_SIM_RENDER_W3R_H

#include <stdint.h>

/*
 * True (1) when sum > -c, where sum = fx * [p+0x58] / [0x10185be4] + fy * [p+0x64] / [0x10185be8],
 * fx = x - [0x10185bd4], fy = [0x10185bf4] - y (screen x, y relative to the centre, y upwards)
 * and c = [p+0x70]. A NaN gives 0.
 */
int __cdecl Render_ScreenToPlane(int x, int y, const uint8_t *p);
/* The inverse in y: screen x for screen row y on the plane p, trunc(-(fy * [p+0x64] / [0x10185be8] + [p+0x70]) * [0x10185be4] / [p+0x58]) + [0x10185bd4]. */
int __cdecl Render_ScreenXForRow(int y, const uint8_t *p);
/*
 * Projects the world point v[0..2] to the screen in place: (x, y) become the screen
 * position as whole-pixel floats, z the depth in camera space. Camera position
 * [0x10185c48],[0x10185c44],[0x10185c4c], rotation rows [0x10185bfc..0x10185c1c], divisor
 * [g_insetProjection +0x18]. Returns 1 when the point is not behind the camera (z sign bit clear) and the
 * pixel lies inside the rectangle [0x10185bd0],[0x10185bec] x [0x10185bf0],[0x10185be0]
 * (limits included), else 0.
 */
int __cdecl Render_ProjectPoint(float *v);

#endif
