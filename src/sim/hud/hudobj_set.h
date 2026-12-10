/*
 * Functions of HGSIM.DLL in 0x1002xxxx.
 */
#ifndef HG_SIM_UNSORTED_1002_W2F_H
#define HG_SIM_UNSORTED_1002_W2F_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* *(p+0x30) = v. */
void __cdecl HudObj_SetWord30(HudPtr p, uint32_t v);

#endif
