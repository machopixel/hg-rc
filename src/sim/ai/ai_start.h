/*
 * Game functions of HGSIM.DLL around 0x100b0000..0x100bffff.
 */
#ifndef HG_SIM_UNSORTED_100B_W10_H
#define HG_SIM_UNSORTED_100B_W10_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Starts the AI order of obj (order word +0x1f8, 0..0x1b): +0x1aa = +0x1a8, the order fields +0x204 / +0x268 / +0x218 /
 * +0x21c / +0x264 cleared, the order timer +0x200 = now + 0x235a and 0x1017e2a8..0x1017e2b0 cleared; then per order the
 * timers (+0x200, +0x204, some random by Rand_Mod), the order values +0x218.. +0x23a, the control bytes of +0x54
 * and the order's helper (Unit_SetJumpjetEnabled, Unit_ClosingRate, Nav_Reach towards the target at 10000.0, Nav_AddAround, the
 * path record Entry_Get / Entry_Claim). */
void __cdecl Ai_StartOrder(UnitPtr obj);

#endif
