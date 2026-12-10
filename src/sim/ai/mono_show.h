/*
 * Small functions in 0x10008123..0x1000c7b4.
 */
#ifndef HG_SIM_UNSORTED_1000_W5B_H
#define HG_SIM_UNSORTED_1000_W5B_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Runs 0x1000b070(obj, arg) when the dword obj[0x1f4] is not 0, else 0x1000b587(obj, arg) (arg is a float, passed on as bits). When that result is not 0 and Target_IsPlayer(word obj[0x1aa]) is true the word [0x101654f2] is incremented. Returns the result. */
int __cdecl Ai_FireTick(UnitPtr obj, uint32_t arg);
/* 1 when value is 0, 1, 9 or 12 (unsigned compare), else 0. */
int __cdecl Ai_KindClass(uint32_t value);

#endif
