#ifndef HG_SIM_WORLD_BOX_CLAMP_H
#define HG_SIM_WORLD_BOX_CLAMP_H
#include <stdint.h>

/* With box, outX, outY, outZ all non-NULL: stores each coordinate clamped to the box and returns 1, else 0. */
int __cdecl Box_ClampPoint(const float *box, float x, float y, float z, float *outX, float *outY, float *outZ);

/* 1 when the point is inside the box, that is when clamping leaves all three coordinates unchanged (NaN counts as unchanged); 0 when box is NULL. */
int __cdecl Box_ContainsPoint(const float *box, float x, float y, float z);

#endif
