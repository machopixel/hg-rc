#ifndef HG_SIM_UTIL_ANGLE_MOVE_H
#define HG_SIM_UTIL_ANGLE_MOVE_H
#include <stdint.h>
#include "../gfx/resource_load.h"
#include "../libm/hg_math.h"
#include "access.h"

/* Moves the angle at obj+8 towards obj+4 (period obj+0x10, rate obj+0xc, time obj+0); returns it (st(0)). */
float __cdecl Angle_MoveTimed(void *rec);

#endif
