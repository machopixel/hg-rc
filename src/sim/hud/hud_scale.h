#ifndef HG_SIM_HUD_HUD_SCALE_H
#define HG_SIM_HUD_HUD_SCALE_H
#include <stdint.h>
#include "../gear/gear_eject.h"
#include "../libm/hg_math.h"

/*
 * Rect_ScalePoint(rect, p, p) with rect = the dword at +0xec of the objects [0x109e893c] and [0x109e8940] and p =
 * 0x10144ec8 and 0x10144ed0 (both points are scaled in place); float [0x10144f38] = (float)[0x109e3e1c] / [g_radarHalf] /
 * [g_radarUnits]; [0x10144f4c] = -1; [0x1017694c] = 0x10176938; 0x10062386().
 */
void __cdecl Hud_ScaleAnchors(void);

#endif
