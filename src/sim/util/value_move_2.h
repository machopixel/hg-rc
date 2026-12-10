#ifndef HG_SIM_UTIL_VALUE_MOVE_2_H
#define HG_SIM_UTIL_VALUE_MOVE_2_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../view/camera_mode.h"
#include "access.h"

/*
 * Moves the float obj+8 towards obj+4 by (now - obj[0]) * (obj+4 - obj+8) / obj+0xc, where now is [0x1015dc78],
 * without overshooting; stores now in obj[0]. Returns the new obj+8 (in st(0)).
 */
float __cdecl Value_MoveTimed(void *obj);

#endif
