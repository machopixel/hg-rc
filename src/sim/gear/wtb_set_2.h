#ifndef HG_SIM_GEAR_WTB_SET_2_H
#define HG_SIM_GEAR_WTB_SET_2_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../world/wtb_set_2.h"

/* Stores x, y, z in the floats g_wtb.scale, g_wtb.scale +0x4, g_wtb.scale +0x8; one whose fabs is below 1e-7f (0x1012bdc4), or NaN, becomes 1.0f. */
void __cdecl Wtb_SetScale(float x, float y, float z);

#endif
