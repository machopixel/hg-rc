/*
 * Game functions of HGSIM.DLL around 0x10080000..0x1008ffff.
 */
#ifndef HG_SIM_UNSORTED_1008_W10_H
#define HG_SIM_UNSORTED_1008_W10_H

#include <stdint.h>
#include "../view/screen_types.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Writes a point moved from pt (two ints) into out and returns out. h = ((rect+0xc) - (rect+4) + 1) / 2 - 2,
 * v = trunc((h + 1) * camera+0x44) - 1 (camera = [0x1014cae0]). Modes 0..3: x - trunc(Math_SinTable(angle + 90)
 * * h), y - trunc(Math_SinTable(angle) * v); 5: (x, y + v); 7: (x, y - v); any other: (0, 0). */
int32_t *__cdecl Pane_EdgePoint(const ScreenRect *rect, const int32_t *pt, uint32_t mode, float angle, int32_t *out);

/* a = fmod(fmod(angle, 360) + 360, 360) (C runtime fmod 0x100fcb30), the centre of rect ((right - left + 1) >> 1,
 * (bottom - top + 1) >> 1) and the mode bits: 1 when 90 <= a <= 270, 2 when not a > 180, 4 when not
 * |sin(a + 90)| >= 1e-7 (Math_SinTable, fabs 0x100fcb70). Returns Pane_EdgePoint(rect, centre, mode,
 * Math_AtanTable(sin(a) * camera+0x44, -sin(a + 90)), out). */
int32_t *__cdecl Pane_AngleToEdge(const ScreenRect *rect, float angle, int32_t *out);

#endif
