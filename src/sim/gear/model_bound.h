#ifndef HG_SIM_GEAR_MODEL_BOUND_H
#define HG_SIM_GEAR_MODEL_BOUND_H
#include "../util/access.h"
#include <stdint.h>
#include "../ai/ai_target.h"
#include "../libm/hg_math.h"

/*
 * For the model at obj+0x2c (word +4 = count of 0x58-byte points from +0x18, coordinates at +0xc/+0x10/+0x14):
 * the centre of the bounding box of the points (seeded with the last point) goes to the floats
 * obj+0x44..0x4c and is copied to obj+0x38..0x40; obj+0x50 = sqrt of the largest squared distance of a point
 * from that centre, divided by the float at g_sightTwo when the byte obj+0xa0 is 'w' or 'W', or by the double
 * at g_sightOneAndHalf when the text at obj+0xa0 contains "ENBP".
 */
void __cdecl Model_BoundCentre(MdlPtr obj);

#endif
