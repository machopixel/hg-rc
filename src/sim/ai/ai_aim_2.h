/*
 * Functions of HGSIM.DLL in 0x100cxxxx.
 */
#ifndef HG_SIM_UNSORTED_100C_W5Y_H
#define HG_SIM_UNSORTED_100C_W5Y_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Unit_SetTargetKey(obj, the word at obj+0x1aa), clears the dword at obj[0x54] + 8, then passes the float
 * Unit_HeadingError(obj) to Ai_FireTick(obj, x).
 */
void __cdecl Ai_AimAtKey(UnitPtr obj);
/* Unit_SetTargetKey(obj, value), then Ai_FireTick(obj, Unit_HeadingError(obj)). Returns 0. */
int __cdecl Ai_AimAndFire(UnitPtr obj, short value);
/* Target_StepSelection(the object in pointer table slot [0x1017b8c8], arg, 2). */
void __cdecl Target_StepCurrent(uint32_t arg);
/* The same with 0x20008 as the last argument. */
void __cdecl Target_StepCurrentAlt(uint32_t arg);

#endif
