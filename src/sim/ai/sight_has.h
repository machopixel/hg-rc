/*
 * The AI line-of-fire check 0x1000aa9e.
 */
#ifndef HG_SIM_UNSORTED_1000_W24_H
#define HG_SIM_UNSORTED_1000_W24_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * The two values the original 0x1000aa9e reads from its never-written [ebp-4] / [ebp-0x64]. A watched original run
 * (223 of 223 reads) showed who leaves them: the unit's own target check just before, Unit_ApplySelection's call of
 * Target_CheckUnit, whose y difference ([ebp-0x3c]) lands on [ebp-4] and whose Vec_ToAngles call's first angle
 * ([ebp-0x10] there) lands on [ebp-0x64]. Target_CheckUnit keeps both of a call that got that far (g_w24TargetSet),
 * and Unit_ApplySelection hands them on to g_w24AimDz / g_w24AimDy, which 0x1000aa9e uses. 0 until the first target
 * check.
 */
extern float g_w24TargetDy, g_w24TargetAngle;
extern int g_w24TargetSet;
extern float g_w24AimDz, g_w24AimDy;

#endif
