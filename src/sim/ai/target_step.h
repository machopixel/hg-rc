/*
 * Small functions of HGSIM.DLL at 0x100c4d63 to 0x100cbdea.
 */
#ifndef HG_SIM_UNSORTED_100C_W5Z_H
#define HG_SIM_UNSORTED_100C_W5Z_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* 0 for NULL; else the original 0x100c4b67(p), or when that is 0 the original 0x100c4a1f(p). */
uint32_t __cdecl Ai_TargetInRange(UnitPtr p);

/* Returns the original 0x100ca670(a, b, flags) where flags is 1, or 0x101 when c is not 0. */
uint32_t __cdecl Target_Step(UnitPtr a, uint32_t b, int c);

/* Returns the original 0x100ca670(entry [dword 0x1017b8c8] of the pointer table at 0x109e8b40, a, 4). */
uint32_t __cdecl Target_StepCurrentNav(uint32_t a);

#endif
