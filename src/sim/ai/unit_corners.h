#ifndef HG_SIM_AI_UNIT_CORNERS_H
#define HG_SIM_AI_UNIT_CORNERS_H
#include <stdint.h>
#include "../hud/hud_radar.h"

/*
 * Tests the eight corners of b's box (+0x284) moved into a's frame (b's angles and position from its object
 * [*b+0x48], then minus a's position and the inverse of a's angles) against a's box. On the first corner inside it
 * stores the corner in *outX, *outY, *outZ (when all three are given) and returns 1; else 0.
 */
int __cdecl Unit_CornersInBox(GearPtr a, GearPtr b, float *outX, float *outY, float *outZ);

#endif
