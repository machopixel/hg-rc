#ifndef HG_SIM_UTIL_QUAT_FROM_H
#define HG_SIM_UTIL_QUAT_FROM_H
#include <stdint.h>
#include "../gear/flashtext_start.h"

/*
 * out = qz * (qy * qx) with qx, qy, qz the rotations (Quat_FromAxisAngle) by a, b, c about the x, y, z axes; `order`
 * picks which angle's rotation sits where: 1 = x inner, y middle, z outer; 0 = y inner, x middle, z outer;
 * 2 = x inner, z middle, y outer. Any other order gives the identity (0, 0, 0, 1). All float work is done by
 * the two callees; this function only moves the values.
 */
void __cdecl Quat_FromAxisAngles(float a, float b, float c, int order, float *out);

#endif
