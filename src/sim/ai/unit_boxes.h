#ifndef HG_SIM_AI_UNIT_BOXES_H
#define HG_SIM_AI_UNIT_BOXES_H
#include <stdint.h>
#include "../hud/hud_draw_12.h"

/* Unit_CornersInBox(a, b, x, y, z), and when that is 0 the same with a and b swapped. */
int __cdecl Unit_BoxesOverlap(GearPtr a, GearPtr b, float *x, float *y, float *z);

#endif
