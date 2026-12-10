/*
 * Game functions of HGSIM.DLL around 0x10040000..0x1004ffff.
 */
#ifndef HG_SIM_UNSORTED_1004_W10_H
#define HG_SIM_UNSORTED_1004_W10_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Picks the animation of obj (+0x90, its speed class +0x94) from its record (obj+0x28): standing, falling (the fall kind of
 * Anim_FallGroup), the control bytes 0x57 / 0x58 / 0x59, the speed tiers of record+0x7c ([0x1012b410]..), crouching / hit
 * states (+0x562); kind-5 objects always 0x17. Then Anim_SetKindFlags and, for the own unit with obj+0x88 bit 8, the step sound. */
void __cdecl Anim_PickForUnit(UnitPtr obj);

#endif
