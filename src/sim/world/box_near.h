#ifndef HG_SIM_WORLD_BOX_NEAR_H
#define HG_SIM_WORLD_BOX_NEAR_H
#include <stdint.h>
#include "../ai/unit_move.h"

/*
 * Whether (x, y, z) is within `radius` of the box `box` (six floats: min / max per axis): the nearest point of the box
 * (Box_ClampPoint) goes to *outX / *outY / *outZ, and the result is 1 when the squared distance to it is not above the
 * squared radius (or is NaN). 0 when box or an out pointer is null.
 *
 * Deviation: the original first compares three of its own never-written locals with 0.0 and
 * returns 0 if any is 0.0 (or NaN); the leftovers it sees are the stack of the rotation helpers its callers ran just
 * before, never 0.0 in play with the original code. The C leaves that test out, so the range test always runs.
 */
int __cdecl Box_NearPoint(const float *box, float x, float y, float z, float radius, float *outX, float *outY,
                         float *outZ);

#endif
